#include "Xs/Xs.h"

#include "Shared.h"
#include "Start/Start.h"

namespace Main
{
	NOXS; NOSTD;

	namespace
	{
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

			if (hIconBig)   SendMessageW(hwnd, WM_SETICON, ICON_BIG, (LPARAM)hIconBig);
			if (hIconSmall) SendMessageW(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)hIconSmall);
		}

		//检查DWM是否可用
		bool IsDWMUsable()
		{
			static const bool ok = [] {
				HMODULE h = LoadLibraryW(L"dwmapi.dll");
				if (!h) return false;

				const bool hasSetAttr = GetProcAddress(h, "DwmSetWindowAttribute") != nullptr;
				const bool hasComp = GetProcAddress(h, "DwmIsCompositionEnabled") != nullptr;
				if (!hasSetAttr || !hasComp) return false;

				using Fn = HRESULT(__stdcall*)(BOOL*);
				BOOL enabled = FALSE;
				return SUCCEEDED(((Fn)GetProcAddress(h, "DwmIsCompositionEnabled"))(&enabled)) && enabled;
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

		//如果DWM可用则设置外观
		if(CanUseDWM)
		{
			XWindow::DWM::SetWindowDarkMode(MainWindow, UD.IsDarkMode);
			XWindow::DWM::ExtendIntoClientArea(MainWindow, -1, -1, -1, -1);
			XWindow::DWM::SetWindowBackType(MainWindow, BACKTYPE_BLUR);
		}
		else
		{
			XWindow::SetBackGroundColor(UD.IsDarkMode ? Color(30, 30, 30) : Color(230, 230, 230));
		}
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
		WindowSize = XWindow::GetWindowSize(MainWindow);

		if (!filesystem::is_directory(L"User"))
		{
			filesystem::create_directory(L"User");
		}

		ofstream WindowSaveOut(AppPath::ExePath / L"User" / L"Window.dat");
		if (WindowSaveOut.is_open())
		{
			WindowSaveOut << to_string(WindowSize.x) << " " << to_string(WindowSize.y);
		}
		WindowSaveOut.close();
	}
}

//启动函数
int main()
{
	xs::XWindow::SetDPIAware();

	//进入初始化
	Main::Init();

	//进入软件逻辑
	Main::App();

	//退出
	Main::Close();
}