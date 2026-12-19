#include "Xs/Xs.h"

#include "Shared.h"
#include "Start/Start.h"

namespace Main
{
	NOXS; NOSTD;

	namespace
	{
		//窗口图标句柄
		//WM_SETICON 只是把句柄交给窗口保存，窗口绘制时才使用该句柄，
		//因此不能在 SendMessage 之后立即 DestroyIcon。
		//这里统一持有句柄，在窗口销毁后（Main::Close）再释放，避免句柄泄漏。
		HICON g_IconBig = nullptr;
		HICON g_IconSmall = nullptr;

		//从资源中设置图标
		void SetWindowIconFromResource(sf::WindowBase& window, int iconId)
		{
			HINSTANCE hInst = GetModuleHandleW(nullptr);
			HWND hwnd = static_cast<HWND>(window.getNativeHandle());

			// 用 LoadImageW 而不是 LoadIconW：LoadIcon 只能加载 SM_CXICON/SM_CYICON 尺寸，
			// LoadImage 可以指定尺寸，能拿到 256x256 那档
			HICON hIconBig = (HICON)LoadImageW(
				hInst, MAKEINTRESOURCEW(iconId), IMAGE_ICON,
				256, 256, LR_DEFAULTCOLOR);
			HICON hIconSmall = (HICON)LoadImageW(
				hInst, MAKEINTRESOURCEW(iconId), IMAGE_ICON,
				16, 16, LR_DEFAULTCOLOR);

			//重复调用时先释放上一次加载的句柄，避免累积泄漏
			if (g_IconBig)   { DestroyIcon(g_IconBig);   g_IconBig = nullptr; }
			if (g_IconSmall) { DestroyIcon(g_IconSmall); g_IconSmall = nullptr; }

			if (hIconBig)
			{
				SendMessageW(hwnd, WM_SETICON, ICON_BIG, (LPARAM)hIconBig);
				g_IconBig = hIconBig;
			}
			if (hIconSmall)
			{
				SendMessageW(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)hIconSmall);
				g_IconSmall = hIconSmall;
			}
		}

		//释放窗口图标句柄
		void ReleaseWindowIcon()
		{
			//先把窗口上的图标摘掉，再销毁句柄，避免窗口继续引用已释放的图标
			if (MainWindow.isOpen())
			{
				HWND hwnd = static_cast<HWND>(MainWindow.getNativeHandle());
				if (g_IconBig)   SendMessageW(hwnd, WM_SETICON, ICON_BIG, 0);
				if (g_IconSmall) SendMessageW(hwnd, WM_SETICON, ICON_SMALL, 0);
			}

			if (g_IconBig)   { DestroyIcon(g_IconBig);   g_IconBig = nullptr; }
			if (g_IconSmall) { DestroyIcon(g_IconSmall); g_IconSmall = nullptr; }
		}

		//检查DWM是否可用
		bool IsDWMUsable()
		{
			static const bool ok = [] {
				HMODULE h = LoadLibraryW(L"dwmapi.dll");
				if (!h) return false;

				using Fn = HRESULT(__stdcall*)(BOOL*);
				Fn fnIsComp = (Fn)GetProcAddress(h, "DwmIsCompositionEnabled");
				const bool hasSetAttr = GetProcAddress(h, "DwmSetWindowAttribute") != nullptr;
				const bool hasComp = fnIsComp != nullptr;

				//失败分支立即释放模块，避免 LoadLibrary 引用计数残留
				if (!hasSetAttr || !hasComp)
				{
					FreeLibrary(h);
					return false;
				}

				BOOL enabled = FALSE;
				const HRESULT hr = fnIsComp(&enabled);

				//注意：这里不能 FreeLibrary。后续 XWindow::DWM::* 仍需使用 dwmapi 中的导出函数，
				//若在此释放，模块引用计数归零后可能被卸载导致调用失效。
				(void)hr;
				return SUCCEEDED(hr) && enabled;
				}();
			return ok;
		}
	}

	//常量计算
	void LoadConst()
	{
		ScreenSize = XSystem::Info::GetScreenSize();

		UI::FontSize = ScreenSize.x / 100;

		UI::FillColor = UD.IsDarkMode ? Color(20, 20, 20, 150) : Color(255, 255, 255, 150);

		UI::RoundSize = ScreenSize.x / 300;
	}

	//软件初始化逻辑
	void Init()
	{
		//设置字体
		XText::SetFont(L"FontLoader.dll");

		//加载用户配置
		UD.LoadUserData(L"Data.dat");

		//计算常量
		LoadConst();

		//检查DWM是否可用
		CanUseDWM = IsDWMUsable();

		//检查上一次的窗口缓存
		int LastW = -1, LastH = -1;
		ifstream WindowSaveIn(AppPath::ExePath / L"User" / L"Window.dat");
		if (WindowSaveIn.is_open())
		{
			WindowSaveIn >> LastW >> LastH;
		}
		WindowSaveIn.close();

		//创建窗口
		XWindow::CreateGraphWindow(MainWindow, L"Anima",-1,-1,LastW,LastH);
		//设置图标
		SetWindowIconFromResource(MainWindow, 101);
		//设置最小大小
		XWindow::SetWindowMinSize(MainWindow, ScreenSize.x / 2, ScreenSize.y / 2);

		//如果DWM可用则设置外观
		if(CanUseDWM)
		{
			XWindow::DWM::SetWindowDarkMode(MainWindow, UD.IsDarkMode);
			XWindow::DWM::ExtendIntoClientArea(MainWindow, -1, -1, -1, -1);
			XWindow::DWM::SetWindowBackType(MainWindow, BACKTYPE_BLUR);
		}
		else
		{
			XWindow::SetBackGroundColor(UD.IsDarkMode ? Color(250, 250, 250) : Color(230, 230, 230));
		}

		//设置基本偏移
		WindowSize = XWindow::GetWindowSize(MainWindow);
		UI::BasicOffset = WindowSize.x / 50;
	}

	//软件主逻辑
	void App()
	{
		//进入开始界面
		Start::Enter();

	}

	//软件退出逻辑
	void Close()
	{
		//缓存上一次的窗口大小
		if(!XMsg::WindowMsg::IsWindowMax() && !XMsg::WindowMsg::IsWindowMin())
		{
			WindowSize = XWindow::GetWindowSize(MainWindow);

			//统一使用 ExePath 拼接的绝对路径，避免与工作目录不一致导致写错位置；
			//使用 error_code 重载，防止异常从退出路径抛出
			std::error_code ec;
			filesystem::create_directories(AppPath::ExePath / L"User", ec);

			ofstream WindowSaveOut(AppPath::ExePath / L"User" / L"Window.dat");
			if (WindowSaveOut.is_open())
			{
				WindowSaveOut << to_string(WindowSize.x) << " " << to_string(WindowSize.y);
			}
			WindowSaveOut.close();
		}

		//释放窗口图标句柄，避免进程退出前残留 GDI/User 对象
		ReleaseWindowIcon();
	}
}

//启动函数
int main()
{
	xs::XWindow::SetDPIAware();
	xs::XBatch::SetBatchType(xs::BATCH_HANDLED);

	//进入初始化
	Main::Init();

	//进入软件逻辑
	Main::App();

	//退出
	Main::Close();
}