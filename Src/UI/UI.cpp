#include "UI.h"

// TabTip 触摸键盘激活需要 COM 基础接口
#include <objbase.h>
// 定位 TabTip 主窗口、等待其创建需要 Win32 API
#include <windows.h>
#include <TlHelp32.h> 
#include <tchar.h> 
#include <shlwapi.h>
#include <wrl/client.h>
#include <WinUser.h>

namespace UI
{
	using namespace xs;

	//工具函数
	namespace ToolFc
	{
		//渐变
		void ChangeInt(int& Value, const int& Min, const int& Max, const int& Speed)
		{
			Value += Speed;

			Value = max(Min, min(Max, Value));
		}

	}

	void RectUI::Draw(RenWin& window)
	{
		using namespace xs;

		pos.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
		pos.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
		size.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
		size.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
	}


	//输入框
#pragma region MyRegion

	/// <summary>
	/// 返回 UTF-8 首字节所引导的字符占用字节数。
	/// </summary>
	/// <param name="b">UTF-8 序列的首字节。</param>
	/// <returns>该字符占用的字节数，非法首字节按单字节处理。</returns>
	static size_t Utf8SeqLen(unsigned char b)
	{
		if ((b & 0x80) == 0x00) return 1;
		if ((b & 0xE0) == 0xC0) return 2;
		if ((b & 0xF0) == 0xE0) return 3;
		if ((b & 0xF8) == 0xF0) return 4;
		return 1;
	}

	size_t InPutRectUI::Utf8CharCount(const std::string& s)
	{
		size_t count = 0, i = 0;
		while (i < s.size())
		{
			i += Utf8SeqLen((unsigned char)s[i]);
			++count;
		}
		return count;
	}

	size_t InPutRectUI::Utf8OffsetByChars(const std::string& s, size_t charCount)
	{
		size_t bytePos = 0, chars = 0;
		while (bytePos < s.size() && chars < charCount)
		{
			bytePos += Utf8SeqLen((unsigned char)s[bytePos]);
			++chars;
		}
		return bytePos;
	}

	std::string InPutRectUI::Utf8Substr(const std::string& s, size_t pos, size_t len)
	{
		size_t start = Utf8OffsetByChars(s, pos);
		size_t end = Utf8OffsetByChars(s, pos + len);
		return s.substr(start, end - start);
	}

	void InPutRectUI::SyncCaretPixel(const std::string& str)
	{
		// 光标像素位置 = 前缀宽度 + 光标前文本宽度；
		// 漏算 prefix 会让有前缀的输入框光标整体左移
		CaretPixelX = XText::GetFontWidth(prefix) +
			XText::GetFontWidth(Utf8Substr(str, 0, CaretPos));
		CurLocalX.value = CurLocalX.end;
		CurLocalX.SetAnimation(CaretPixelX, 10 / CurSpeed);
	}

	void InPutRectUI::SetCaretFromMouse(int mouseX, const std::string& str)
	{
		// 统一坐标系：鼠标点相对 fx 的偏移与「前缀宽度 + 光标前文本宽度」直接比较，
		// 避免扣除再叠加前缀宽度带来的二次误差
		const float PrefixW = XText::GetFontWidth(prefix);
		const float localX = (float)(mouseX - fx);
		size_t bestPos = 0;
		float bestDist = FLT_MAX;

		size_t total = Utf8CharCount(str);
		for (size_t i = 0; i <= total; ++i)
		{
			// 候选光标位置（含前缀）与鼠标位置同为 fx 基准坐标
			float px = PrefixW + XText::GetFontWidth(Utf8Substr(str, 0, i));
			float dist = std::fabs(px - localX);
			if (dist < bestDist)
			{
				bestDist = dist;
				bestPos = i;
			}
		}
		CaretPos = bestPos;
		SyncCaretPixel(str);
	}

	void InPutRectUI::ApplyNum(int& num)
	{
		if (numstr.empty())
			return;

		try
		{
			int temp = std::stoi(numstr);

			if (EnableClampMin && temp < nummin)
				temp = nummin;

			if (EnableClampMax && temp > nummax)
				temp = nummax;

			num = temp;
			numstr.clear();
		}
		catch (...)
		{
			// 非法输入，回滚
			num = 0;
			numstr.clear();
		}
	}

	static int BarWidth = XSystem::Info::GetScreenSize().x * 0.001;

	/// <summary>
	/// 唤起 Windows 任务栏的触摸键盘（TabTip / 触摸键盘）。
	/// 优先向任务栏触摸键盘窗口发送系统定义的显示消息（与点击任务栏图标同一机制），
	/// 该方式无需等待进程启动；任务栏窗口尚未创建时才回退到直接启动 TabTip.exe。
	/// </summary>
	/// <exception cref="std::exception">窗口消息发送失败时可能由系统抛出，实际以返回值判断。</exception>
	/// BOOL GetPidByProcessName(TCHAR *pProcess, DWORD *dwPid) 
	
	static const GUID CLSID_UIHostNoLaunch =
	{ 0x4ce576fa,0x83dc,0x4f88,{0x95,0x1c,0x9d,0x07,0x82,0xb4,0xe3,0x76} };
	static const GUID IID_ITipInvocation =
	{ 0x37c994e7,0x432b,0x4834,{0xa2,0xf7,0xdc,0xe1,0xf1,0x3b,0x83,0x4b} };
	struct ITipInvocation : IUnknown { virtual HRESULT STDMETHODCALLTYPE Toggle(HWND) = 0; };

	static void AllowDesktopTabTip() {
		HKEY k;
		if (RegCreateKeyExW(HKEY_CURRENT_USER,
			L"SOFTWARE\\Microsoft\\TabletTip\\1.7", 0, nullptr,
			REG_OPTION_NON_VOLATILE, KEY_SET_VALUE, nullptr, &k, nullptr) == ERROR_SUCCESS) {
			DWORD v = 1;
			RegSetValueExW(k, L"EnableDesktopModeAutoInvoke", 0, REG_DWORD, (BYTE*)&v, 4);
			RegSetValueExW(k, L"DisableNewKeyboardExperience", 0, REG_DWORD, (BYTE*)&v, 4); // 回旧版布局，Win11 更稳
			RegCloseKey(k);
		}
	}

	static bool TabTipVisible() {
		HWND h = FindWindowW(L"IPTip_Main_Window", nullptr);
		if (!h) return false;
		LONG s = GetWindowLongW(h, GWL_STYLE);
		return (s & WS_VISIBLE) && !(s & WS_DISABLED);
	}

	bool IsTouchOrTabletContext()
	{
		return GetSystemMetrics(SM_CONVERTIBLESLATEMODE) == 0;
	}
	bool IsAutoTouchKeyboardAllowed()
	{
		HKEY hKey;
		if (RegOpenKeyExW(
			HKEY_CURRENT_USER,
			L"Software\\Microsoft\\TabletTip\\1.7",
			0,
			KEY_READ,
			&hKey) != ERROR_SUCCESS)
		{
			return true; // 默认允许
		}

		DWORD v = 0;
		DWORD sz = sizeof(v);

		// Win11 核心：桌面模式自动调用
		if (RegQueryValueExW(hKey, L"EnableDesktopModeAutoInvoke",
			nullptr, nullptr, (LPBYTE)&v, &sz) == ERROR_SUCCESS)
		{
			if (v == 0) { RegCloseKey(hKey); return false; }
		}

		// 期望可见性（0=隐藏/从不，2=自动）
		v = 0; sz = sizeof(v);
		if (RegQueryValueExW(hKey, L"TipbandDesiredVisibility",
			nullptr, nullptr, (LPBYTE)&v, &sz) == ERROR_SUCCESS)
		{
			if (v == 0 || v == 2) { RegCloseKey(hKey); return false; }
		}

		// 兼容旧版（Win10 可能有）
		v = 0; sz = sizeof(v);
		if (RegQueryValueExW(hKey, L"EnableAutotoolbars",
			nullptr, nullptr, (LPBYTE)&v, &sz) == ERROR_SUCCESS)
		{
			if (v == 0) { RegCloseKey(hKey); return false; }
		}

		RegCloseKey(hKey);
		return true;
	}

	// 在自己窗口里“点输入框”时调，别在鼠标按下同步调
	void ShowTabTip() {
		AllowDesktopTabTip();
		HWND hw = GetForegroundWindow();

		if (!IsAutoTouchKeyboardAllowed()) return;

		// 先起进程兜底（Win11 可能没用，但无害）
		ShellExecuteW(nullptr, L"open",
			L"C:\\Program Files\\Common Files\\microsoft shared\\ink\\TabTip.exe",
			nullptr, nullptr, SW_HIDE);
	}

	//字符
	void InPutRectUI::Draw(Rt& dest, std::string& str)
	{
		int TempX = x - w * CenterX, TempY = y - h * CenterY;

		CurLocalX.UpdateAnimation(XEase::EaseBasic::easeOut, 7);

		// === 鼠标点击 ===
		if (XMsg::MouseMsg::IsMouseDown(VK::MouseLeft))
		{
			if (XMsg::MouseMsg::IsMouseIn(TempX, TempY, w, h))
			{
				// 仅在获得焦点的瞬间弹出屏幕键盘，避免按住鼠标时重复启动
				if (!IsCin)
					ShowTabTip();
				IsCin = true;
				SetCaretFromMouse(XMsg::MouseMsg::GetMousePosWindow().x, str);
			}
			else
			{
				IsCin = false;
				CaretPos = Utf8CharCount(str);
				SyncCaretPixel(str);
				CurClock = 30;
			}
		}

		if (IsCin)
		{
			// IME 位置
			if (CurClock < 30) CurClock += CurSpeed;
			else
			{
				CurClock = 0;
				XMsg::KeyMsg::SetIMEPos(fx + CaretPixelX, y);
			}

			// === 键盘 ← → ===
			if (XMsg::KeyMsg::IsKeyDown(VK_LEFT) && CaretPos > 0)
			{
				--CaretPos;
				SyncCaretPixel(str);
			}
			if (XMsg::KeyMsg::IsKeyDown(VK_RIGHT) &&
				CaretPos < Utf8CharCount(str))
			{
				++CaretPos;
				SyncCaretPixel(str);
			}

			std::string cinstr = XMsg::KeyMsg::GetInPut();
			if (!cinstr.empty())
			{
				if (cinstr == "/b")
				{
					if (CaretPos > 0)
					{
						std::string before = Utf8Substr(str, 0, CaretPos - 1);
						std::string after = Utf8Substr(str, CaretPos, Utf8CharCount(str));
						str = before + after;
						--CaretPos;
						SyncCaretPixel(str);
					}
				}
				else if (cinstr == "/n")
				{
					IsCin = false;
					CaretPos = Utf8CharCount(str);
					SyncCaretPixel(str);
					CurClock = 30;
				}
				else
				{
					std::string before = Utf8Substr(str, 0, CaretPos);
					std::string after = Utf8Substr(str, CaretPos, Utf8CharCount(str));
					str = before + cinstr + after;

					CaretPos += Utf8CharCount(cinstr);

					SyncCaretPixel(str);
				}
			}

			if (XMsg::KeyMsg::Keystate(VK::Enter))
			{
				IsCin = false;
				CaretPos = Utf8CharCount(str);
				SyncCaretPixel(str);
				CurClock = 30;
			}
		}
		else
		{
			CaretPos = Utf8CharCount(str);
			SyncCaretPixel(str);
		}

		// 光标闪烁
		if (IsCin && (CurClock < 15 || CurLocalX.IsAnimation()))
			ToolFc::ChangeInt(CurAlpha, 0, 255, 100 * CurSpeed);
		else
			ToolFc::ChangeInt(CurAlpha, 0, 255, -50 * CurSpeed);

		// 绘制
		if (IsCin || !str.empty())
		{
			XText::SetFontColor(XColor::AlphaColor(CurColor, CurAlpha));
			XText::Xyprintf(fx + CurLocalX.value + BarWidth, fy, "I", dest);
			XText::SetFontColor(TextColor);
			XText::Xyprintf(fx, fy, prefix + str + Suffix, dest);
		}
		else
		{
			XText::SetFontColor(TipColor);
			XText::Xyprintf(fx, fy, tips, dest);
		}
	}

	//数字
	void InPutRectUI::Draw(Rt& dest, int& num)
	{
		int TempX = x - w * CenterX, TempY = y - h * CenterY;
		CurLocalX.UpdateAnimation(XEase::EaseBasic::easeOut, 7);

		if (XMsg::MouseMsg::IsMouseDown(VK::MouseLeft))
		{
			if (XMsg::MouseMsg::IsMouseIn(TempX, TempY, w, h))
			{
				if (!IsCin)
				{
					ShowTabTip();
					IsCin = true;
					numstr = std::to_string(num);
					CaretPos = Utf8CharCount(numstr);
					SyncCaretPixel(numstr);
				}
			}
			else
			{
				IsCin = false;
				CaretPos = Utf8CharCount(numstr);
				SyncCaretPixel(numstr);

				ApplyNum(num);

				CurClock = 30;
			}
		}

		if (IsCin)
		{
			if (CurClock < 30) CurClock += CurSpeed;
			else
			{
				CurClock = 0;
				XMsg::KeyMsg::SetIMEPos(fx + CaretPixelX, y);
			}

			if (XMsg::KeyMsg::IsKeyDown(VK_LEFT) && CaretPos > 0)
			{
				--CaretPos;
				SyncCaretPixel(numstr);
			}
			if (XMsg::KeyMsg::IsKeyDown(VK_RIGHT) &&
				CaretPos < Utf8CharCount(numstr))
			{
				++CaretPos;
				SyncCaretPixel(numstr);
			}

			std::string cinstr = XMsg::KeyMsg::GetInPut();
			if (!cinstr.empty())
			{
				if (cinstr == "/b")
				{
					if (CaretPos > 0)
					{
						std::string before = Utf8Substr(numstr, 0, CaretPos - 1);
						std::string after = Utf8Substr(numstr, CaretPos, Utf8CharCount(numstr));
						numstr = before + after;
						--CaretPos;
						SyncCaretPixel(numstr);
					}
				}
				else if (cinstr == "/n")
				{
					IsCin = false;
					ApplyNum(num);
					CaretPos = Utf8CharCount(numstr);
					SyncCaretPixel(numstr);
					CurClock = 30;
				}
				else if (cinstr != " " && cinstr != "/n")
				{
					// 数字框只接受数字字符，过滤掉其它输入
					std::string digit = XMsg::KeyMsg::GetInPutNumber("");
					if (!digit.empty())
					{
						std::string before = Utf8Substr(numstr, 0, CaretPos);
						std::string after = Utf8Substr(numstr, CaretPos, Utf8CharCount(numstr));
						numstr = before + digit + after;
						++CaretPos;
						SyncCaretPixel(numstr);
					}
				}
			}

			if (XMsg::KeyMsg::Keystate(VK::Enter))
			{
				IsCin = false;
				ApplyNum(num);
				CaretPos = Utf8CharCount(numstr);
				SyncCaretPixel(numstr);
				CurClock = 30;
			}
		}
		else
		{
			CaretPos = Utf8CharCount(std::to_string(num));
			SyncCaretPixel(std::to_string(num));
		}

		if (IsCin && (CurClock < 15 || CurLocalX.IsAnimation()))
			ToolFc::ChangeInt(CurAlpha, 0, 255, 100 * CurSpeed);
		else
			ToolFc::ChangeInt(CurAlpha, 0, 255, -50 * CurSpeed);

		if (IsCin)
		{
			XText::SetFontColor(XColor::AlphaColor(CurColor, CurAlpha));
			XText::Xyprintf(fx + CurLocalX.value + BarWidth, fy, "I", dest);
			XText::SetFontColor(TextColor);
			XText::Xyprintf(fx, fy, prefix + numstr + Suffix, dest);
		}
		else
		{
			XText::SetFontColor(XColor::AlphaColor(CurColor, CurAlpha));
			XText::Xyprintf(fx + CurLocalX.value + BarWidth, fy, "I", dest);
			XText::SetFontColor(TextColor);
			XText::Xyprintf(fx, fy, prefix + std::to_string(num) + Suffix, dest);
		}
	}

#pragma endregion
}