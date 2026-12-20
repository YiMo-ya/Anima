#include "NewProject.h"
#include "ProjectManager/ProjectManager.h"
#include "UI/UI.h"

AnimaProject NewCreateProject;

bool CanCreate = true;

namespace NewProject
{
	static bool NeedReturnToMain = false;
	int StartClock = 50;

	std::wstring TrimMiddle(const std::wstring& str, size_t maxLen)
	{
		const std::wstring ellipsis = L"...";

		if (str.length() <= maxLen)
			return str;

		if (maxLen <= ellipsis.length())
			return ellipsis.substr(0, maxLen);

		size_t keep = maxLen - ellipsis.length();
		size_t head = keep / 2;
		size_t tail = keep - head;

		return str.substr(0, head) + ellipsis + str.substr(str.length() - tail);
	}

	namespace NewProjectUI
	{
		bool NeedResizeAnimation = false;

		void DrawTitle()
		{
			using namespace xs;
			using namespace std;

			RenWin& window = MainWindow;

			//动画
			static EV2 pos;
			static EV alpha;

			static EV LineX, LineX2;

			//初始化
			static bool init = false;
			if (!init || (NeedResizeAnimation && StartClock == 49))
			{
				init = true;

				pos.x.SetAnimationStartValue(WindowSize.x / 50);
				pos.y.SetAnimationStartValue(WindowSize.y / 15 + UI::BasicOffset);
				pos.y.SetAnimation(WindowSize.y / 15);

				LineX.SetAnimationStartValue(WindowSize.x / 8);
				LineX.SetAnimation(WindowSize.x / 5,15);
				LineX2.SetAnimationStartValue(WindowSize.x * 0.95);
			}

			if (XMsg::WindowMsg::IsWindowResize())
			{
				pos.x.SetAnimation(WindowSize.x / 50, 15);
				pos.y.SetAnimation(WindowSize.y / 15, 15);

				LineX.SetAnimation(WindowSize.x / 5,15);
				LineX2.SetAnimation(WindowSize.x * 0.95, 15);
			}

			pos.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
			pos.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
			LineX.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
			LineX2.UpdateAnimation(XEase::EaseBasic::easeOut, 4);

			static Color FontColor = UD.IsDarkMode ? Color::White : Color::Black;
			static int FontSize = UI::FontSize * 2.5;
			if (alpha.IsAnimation()) FontColor.a = alpha.value;
			else FontColor.a = 255;
			XText::SetFontConfig(FontColor, FontSize);
			XText::SetFontAdjust(ADJUST_LEFT, ADJUST_CENTER);

			XText::Xyprintf(pos.x.value, pos.y.value, L"新建项目", window);

			XGraph::SetColor(UI::MainColor);
			static int lw = ScreenSize.x / 500;
			XGraph::LineShape::SetLineWidth(lw);
			XGraph::LineShape::Line(LineX.value, pos.y.value, LineX2.value, pos.y.value, window);
		}

		void DrawButtom()
		{
			using namespace std;
			using namespace xs;

			RenWin& window = MainWindow;

			static EV2 pos[2];
			static int w = ScreenSize.x / 13, h = ScreenSize.y / 35;

			//初始化
			static bool init = false;
			if (!init || (NeedResizeAnimation && StartClock == 29))
			{
				init = true;

				pos[0].x.SetAnimationStartValue(WindowSize.x - w * 2.2 - WindowSize.x / 30);
				pos[0].y.SetAnimationStartValue(WindowSize.y - h * 1.5 + UI::BasicOffset);
				pos[0].y.SetAnimation(WindowSize.y - h * 1.5,15);
				pos[1].x.SetAnimationStartValue(WindowSize.x - w * 1.1 - WindowSize.x / 30);
				pos[1].y.SetAnimationStartValue(WindowSize.y - h * 1.5 + UI::BasicOffset);
				pos[1].y.SetAnimation(WindowSize.y - h * 1.5,15);
			}

			//坐标适应
			if (XMsg::WindowMsg::IsWindowResize())
			{
				pos[0].x.SetAnimation(WindowSize.x - w * 2.2 - WindowSize.x / 30,15);
				pos[0].y.SetAnimation(WindowSize.y - h * 1.5, 15);
				pos[1].x.SetAnimation(WindowSize.x - w * 1.1 - WindowSize.x / 30,15);
				pos[1].y.SetAnimation(WindowSize.y - h * 1.5, 15);
			}

			//动画
			pos[0].x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
			pos[0].y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
			if(pos[0].y.frame > 2)
			{
				pos[1].x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				pos[1].y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
			}

			static int CreateBackAlpha = 0;

			//绘制按钮
			XGraph::SetFillColor(Color(150, 150, 150));
			XGraph::RectangleShape::FillRoundRect_WithoutBorder(pos[0].x.value, pos[0].y.value, w, h, UI::RoundSize, window);
			if (CanCreate)
			{
				if (CreateBackAlpha + 40 < 255) CreateBackAlpha += 40;
				else CreateBackAlpha = 255;
			}
			else
			{
				if (CreateBackAlpha - 20 > 0) CreateBackAlpha -= 20;
				else CreateBackAlpha = 0;
			}
			if(CreateBackAlpha == 255)
			{
				XGraph::SetFillColor(UI::MainColor);
				XGraph::RectangleShape::FillRoundRect_WithoutBorder(pos[1].x.value, pos[1].y.value, w, h, UI::RoundSize, window);
			}
			else if(CreateBackAlpha > 0)
			{
				XGraph::SetFillColor(UI::MainColor);
				XGraph::RectangleShape::FillRoundRect_WithoutBorder(pos[1].x.value, pos[1].y.value, w, h, UI::RoundSize, window);
				XGraph::SetFillColor(Color(150, 150, 150,255 - CreateBackAlpha));
				XGraph::RectangleShape::FillRoundRect_WithoutBorder(pos[1].x.value, pos[1].y.value, w, h, UI::RoundSize, window);
			}
			else
			{
				XGraph::SetFillColor(Color(150,150,150));
				XGraph::RectangleShape::FillRoundRect_WithoutBorder(pos[1].x.value, pos[1].y.value, w, h, UI::RoundSize, window);
			}
			//绘制文字
			static int FontSize = UI::FontSize;
			Color FontColor = UD.IsDarkMode ? Color::White : Color::Black;
			XText::SetFontConfig(FontColor, FontSize);
			XText::SetFontAdjust(ADJUST_CENTER, ADJUST_CENTER);
			XText::Xyprintf(pos[0].x.value + w / 2, pos[0].y.value + h / 2, L"返回", window);
			XText::Xyprintf(pos[1].x.value + w / 2, pos[1].y.value + h / 2, L"创建", window);

			//消息处理
			if (XMsg::MouseMsg::IsMouseDown(VK::MouseLeft))
			{
				//返回
				if (XMsg::MouseMsg::IsMouseIn(pos[0].x.value, pos[0].y.value, w, h))
				{
					NeedReturnToMain = true;
				}
				//创建
				if (XMsg::MouseMsg::IsMouseIn(pos[1].x.value, pos[1].y.value, w, h))
				{
					ProjectManager::CreateProject(NewCreateProject.ProjectPath, NewCreateProject);
				}
			}
		}

		void DrawMySelfProject()
		{
			using namespace std;
			using namespace xs;

			RenWin& window = MainWindow;

			static int BasicNewOffset = ScreenSize.y / 15;

			//子计时器
			static int StartClockSub = 50;

			if (StartClockSub > 0) StartClockSub -= 1;
			if (NeedResizeAnimation && StartClock == 44) StartClockSub = 50;

			//绘制标题
#pragma region MyRegion
			if(StartClockSub < 50)
			{
				static int FontSize = UI::FontSize * 1.5;
				static Color FontColor = UD.IsDarkMode ? Color::White : Color::Black;

				static EV2 pos;
				static EV Alpha;

				//初始化
				static bool init = false;
				if (!init || (NeedResizeAnimation && StartClockSub == 49))
				{
					init = true;

					pos.x.SetAnimationStartValue(WindowSize.x / 30);
					pos.y.SetAnimationStartValue(WindowSize.y / 6 + UI::BasicOffset);
					pos.y.SetAnimation(WindowSize.y / 6,15);

					Alpha.SetAnimationStartValue(0);
					Alpha.SetAnimation(255, 15);
				}

				//位置适应
				if (XMsg::WindowMsg::IsWindowResize())
				{
					pos.x.SetAnimation(WindowSize.x / 30,15);
					pos.y.SetAnimation(WindowSize.y / 6, 15);
				}

				//更新动画
				pos.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				pos.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				Alpha.UpdateAnimation(XEase::EaseBasic::easeOut, 4);

				//绘制
				if (Alpha.IsAnimation()) FontColor.a = Alpha.value;
				else FontColor.a = 255;
				XText::SetFontConfig(FontColor, FontSize);
				XText::SetFontAdjust(ADJUST_LEFT, ADJUST_CENTER);
				XText::Xyprintf(pos.x.value, pos.y.value, L"配置Anima项目", window);
			}
#pragma endregion

			//绘制项目名称
#pragma region MyRegion
			if(StartClockSub < 45)
			{
				static UI::InPutRectUI Input;

				static int FontSize = UI::FontSize;
				static Color FontColor = UD.IsDarkMode ? Color::White : Color::Black;

				static EV2 pos;
				static EV Alpha;

				static EV2 size;

				//初始化
				static bool init = false;
				if (!init || (NeedResizeAnimation && StartClockSub == 44))
				{
					init = true;

					pos.x.SetAnimationStartValue(WindowSize.x / 30);
					pos.y.SetAnimationStartValue(WindowSize.y / 6 + BasicNewOffset * 0.75 + UI::BasicOffset);
					pos.y.SetAnimation(WindowSize.y / 6 + BasicNewOffset * 0.75, 15);

					size.x.SetAnimationStartValue(WindowSize.x / 3);
					size.y.SetAnimationStartValue(ScreenSize.y / 30);

					//设置输入框

					Input.CurSpeed = 1;
					Input.CurColor = Input.TextColor = UD.IsDarkMode ? Color::White : Color::Black;

					Alpha.SetAnimationStartValue(0);
					Alpha.SetAnimation(255, 15);
				}

				//位置适应
				if (XMsg::WindowMsg::IsWindowResize())
				{
					pos.x.SetAnimation(WindowSize.x / 30, 15);
					pos.y.SetAnimation(WindowSize.y / 6 + BasicNewOffset * 0.75, 15);

					size.x.SetAnimation(WindowSize.x / 3,15);
					size.y.SetAnimation(ScreenSize.y / 30,15);
				}

				Input.x = pos.x.value, Input.y = pos.y.value + BasicNewOffset / 4;
				Input.w = size.x.value, Input.h = ScreenSize.y / 30;
				Input.fx = Input.x + UI::BasicOffset / 2;
				Input.fy = Input.y + Input.h / 2;

				//更新动画
				pos.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				pos.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				size.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				size.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				Alpha.UpdateAnimation(XEase::EaseBasic::easeOut, 4);

				//绘制
				if (Alpha.IsAnimation()) FontColor.a = Alpha.value;
				else FontColor.a = 255;
				if(!NewCreateProject.ProjectName.empty())
				{
					XText::SetFontConfig(FontColor, FontSize);
					XText::SetFontAdjust(ADJUST_LEFT, ADJUST_CENTER);
					XText::Xyprintf(pos.x.value + BasicNewOffset / 4, pos.y.value, L"项目名称", window);
				}
				else
				{
					if (Alpha.IsAnimation()) XText::SetFontConfig(Color(255,100,100,Alpha.value), FontSize);
					else XText::SetFontConfig(Color(255, 100, 100), FontSize);
					XText::SetFontAdjust(ADJUST_LEFT, ADJUST_CENTER);
					XText::Xyprintf(pos.x.value + BasicNewOffset / 4, pos.y.value, L"项目名称不能为空", window);
				}

				//绘制输入框
				static Color FillColor = UI::FillColor;
				if(Alpha.IsAnimation()) FillColor.a = Alpha.value / 1.5;
				else FillColor.a = 255 / 1.5;
				XGraph::SetFillColor(FillColor);
				XGraph::RectangleShape::FillRoundRect_WithoutBorder(
					pos.x.value, pos.y.value + BasicNewOffset / 4, size.x.value, size.y.value,UI::RoundSize, window);
				
				//绘制边框
				static int BorderAlpha = 0;
				if (BorderAlpha > 0)
				{
					static Color BorderColor = UI::MainColor;
					BorderColor.a = BorderAlpha;
					XGraph::SetColor(BorderColor);

					static int lw = max(0, ScreenSize.x / 1000.0);
					XGraph::LineShape::SetLineWidth(lw);

					XGraph::SetColor(BorderColor);
					XGraph::RectangleShape::RoundRect(
						pos.x.value, pos.y.value + BasicNewOffset / 4, size.x.value, size.y.value, UI::RoundSize, window);
				}
				if (XMsg::MouseMsg::IsMouseIn(
						pos.x.value, pos.y.value + BasicNewOffset / 4, size.x.value, size.y.value) || Input.IsCin)
				{
					if (BorderAlpha + 40 < 255) BorderAlpha += 40;
					else BorderAlpha = 255;
				}
				else
				{
					if (BorderAlpha - 20 > 0) BorderAlpha -= 20;
					else BorderAlpha = 0;
				}

				Input.Draw(window, NewCreateProject.ProjectName);
			}
#pragma endregion

			//绘制项目位置
#pragma region MyRegion
			if (StartClockSub < 40)
			{
				static int FontSize = UI::FontSize;
				static Color FontColor = UD.IsDarkMode ? Color::White : Color::Black;

				static EV2 pos;
				static EV Alpha;

				static EV2 size;

				static IMAGE Icon;

				//初始化
				static bool init = false;
				if (!init || (NeedResizeAnimation && StartClockSub == 39))
				{
					pos.x.SetAnimationStartValue(WindowSize.x / 30);
					pos.y.SetAnimationStartValue(WindowSize.y / 6 + BasicNewOffset * 1.75 + UI::BasicOffset);
					pos.y.SetAnimation(WindowSize.y / 6 + BasicNewOffset * 1.75, 15);

					size.x.SetAnimationStartValue(WindowSize.x / 3);
					size.y.SetAnimationStartValue(ScreenSize.y / 30);

					Alpha.SetAnimationStartValue(0);
					Alpha.SetAnimation(255, 15);

					if (!init)
					{
						XImage::NewImage(Icon,AppPath::ImgPath / L"NewProject" / L"Open.dll");
					}

					init = true;
				}

				//位置适应
				if (XMsg::WindowMsg::IsWindowResize())
				{
					pos.x.SetAnimation(WindowSize.x / 30, 15);
					pos.y.SetAnimation(WindowSize.y / 6 + BasicNewOffset * 1.75, 15);

					size.x.SetAnimation(WindowSize.x / 3, 15);
					size.y.SetAnimation(ScreenSize.y / 30, 15);
				}

				//更新动画
				pos.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				pos.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				size.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				size.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				Alpha.UpdateAnimation(XEase::EaseBasic::easeOut, 4);

				//绘制
				if (Alpha.IsAnimation()) FontColor.a = Alpha.value;
				else FontColor.a = 255;
				XText::SetFontConfig(FontColor, FontSize);
				XText::SetFontAdjust(ADJUST_LEFT, ADJUST_CENTER);
				XText::Xyprintf(pos.x.value + BasicNewOffset / 4, pos.y.value, L"项目位置", window);

				//绘制输入框
				static Color FillColor = UI::FillColor;
				if (Alpha.IsAnimation()) FillColor.a = Alpha.value / 1.5;
				else FillColor.a = 255 / 1.5;
				XGraph::SetFillColor(FillColor);
				XGraph::RectangleShape::FillRoundRect_WithoutBorder(
					pos.x.value, pos.y.value + BasicNewOffset / 4, size.x.value, size.y.value, UI::RoundSize, window);

				//绘制边框
				static int BorderAlpha = 0;
				if (BorderAlpha > 0)
				{
					static Color BorderColor = UI::MainColor;
					BorderColor.a = BorderAlpha;
					XGraph::SetColor(BorderColor);

					static int lw = max(0, ScreenSize.x / 1000.0);
					XGraph::LineShape::SetLineWidth(lw);

					XGraph::SetColor(BorderColor);
					XGraph::RectangleShape::RoundRect(
						pos.x.value, pos.y.value + BasicNewOffset / 4, size.x.value, size.y.value, UI::RoundSize, window);
				}
				if (XMsg::MouseMsg::IsMouseIn(
					pos.x.value, pos.y.value + BasicNewOffset / 4, size.x.value, size.y.value))
				{
					if (BorderAlpha + 40 < 255) BorderAlpha += 40;
					else BorderAlpha = 255;
				}
				else
				{
					if (BorderAlpha - 20 > 0) BorderAlpha -= 20;
					else BorderAlpha = 0;
				}

				//绘制路径
				XText::SetFontAdjust(ADJUST_LEFT, ADJUST_CENTER);
				XText::Xyprintf(
					pos.x.value + UI::BasicOffset / 2,
					pos.y.value + BasicNewOffset / 4 + size.y.value / 2,
					TrimMiddle(NewCreateProject.ProjectPath.wstring(), size.x.value / 13), window);

				static float Scale = size.y.value / 512.0;
				XImage::PutScaleImage(Icon,
					pos.x.value + size.x.value * 0.99,
					pos.y.value + size.y.value / 2 + BasicNewOffset / 4,
					Scale, Scale,window, 1, 0.5);

				if (XMsg::MouseMsg::IsMouseDown(VK::MouseLeft))
				{
					if (XMsg::MouseMsg::IsMouseIn(pos.x.value, pos.y.value + BasicNewOffset / 4, size.x.value, size.y.value))
					{
						 filesystem::path ChoosePath = XFile::Pick::PickFolder("选择项目位置", XFile::GetDir::Desktop().string(), window.getNativeHandle());
						 if(filesystem::exists(ChoosePath))
						 {
							 NewCreateProject.ProjectPath = ChoosePath;
						 }
					}
				}
			}
#pragma endregion

			//绘制项目大小
#pragma region MyRegion
			if (StartClockSub < 35)
			{
				static UI::InPutRectUI Input[2];

				static int FontSize = UI::FontSize;
				static Color FontColor = UD.IsDarkMode ? Color::White : Color::Black;

				static EV2 pos;
				static EV Alpha;

				static EV2 size;

				//初始化
				static bool init = false;
				if (!init || (NeedResizeAnimation && StartClockSub == 34))
				{
					init = true;

					pos.x.SetAnimationStartValue(WindowSize.x / 30);
					pos.y.SetAnimationStartValue(WindowSize.y / 6 + BasicNewOffset * 2.75 + UI::BasicOffset);
					pos.y.SetAnimation(WindowSize.y / 6 + BasicNewOffset * 2.75, 15);

					size.x.SetAnimationStartValue(WindowSize.x / 3);
					size.y.SetAnimationStartValue(ScreenSize.y / 30);

					//设置输入框

					Input[1].CurSpeed = 1;
					Input[1].CurColor = Input[1].TextColor = UD.IsDarkMode ? Color::White : Color::Black;

					Input[0].CurSpeed = 1;
					Input[0].CurColor = Input[0].TextColor = UD.IsDarkMode ? Color::White : Color::Black;

					Input[0].nummin = 1;
					Input[0].EnableClampMin = true;
					Input[1].nummin = 1;
					Input[1].EnableClampMin = true;

					Alpha.SetAnimationStartValue(0);
					Alpha.SetAnimation(255, 15);
				}

				//位置适应
				if (XMsg::WindowMsg::IsWindowResize())
				{
					pos.x.SetAnimation(WindowSize.x / 30, 15);
					pos.y.SetAnimation(WindowSize.y / 6 + BasicNewOffset * 2.75, 15);

					size.x.SetAnimation(WindowSize.x / 3, 15);
					size.y.SetAnimation(ScreenSize.y / 30, 15);

					
				}

				//设置输入框
				Input[1].x = pos.x.value + size.x.value / 2 + BasicNewOffset / 10,
					Input[1].y = pos.y.value + BasicNewOffset / 4;
				Input[1].w = size.x.value / 2 - BasicNewOffset / 10, Input[1].h = ScreenSize.y / 30;
				Input[1].fx = Input[1].x + UI::BasicOffset / 2;
				Input[1].fy = Input[1].y + Input[1].h / 2;

				Input[0].x = pos.x.value,
					Input[0].y = pos.y.value + BasicNewOffset / 4;
				Input[0].w = size.x.value / 2 - BasicNewOffset / 10, Input[0].h = ScreenSize.y / 30;
				Input[0].fx = Input[0].x + UI::BasicOffset / 2;
				Input[0].fy = Input[0].y + Input[0].h / 2;

				//更新动画
				pos.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				pos.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				size.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				size.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				Alpha.UpdateAnimation(XEase::EaseBasic::easeOut, 4);

				//绘制
				if (Alpha.IsAnimation()) FontColor.a = Alpha.value;
				else FontColor.a = 255;
				XText::SetFontConfig(FontColor, FontSize);
				XText::SetFontAdjust(ADJUST_LEFT, ADJUST_CENTER);
				XText::Xyprintf(pos.x.value + BasicNewOffset / 4, pos.y.value, L"项目分辨率", window);

				//绘制输入框
				static Color FillColor = UI::FillColor;
				if (Alpha.IsAnimation()) FillColor.a = Alpha.value / 1.5;
				else FillColor.a = 255 / 1.5;
				XGraph::SetFillColor(FillColor);
				XGraph::RectangleShape::FillRoundRect_WithoutBorder(
					pos.x.value,
					pos.y.value + BasicNewOffset / 4,
					size.x.value / 2 - BasicNewOffset / 10,
					size.y.value, UI::RoundSize, window);

				XGraph::SetFillColor(FillColor);
				XGraph::RectangleShape::FillRoundRect_WithoutBorder(
					pos.x.value + size.x.value / 2 + BasicNewOffset / 10,
					pos.y.value + BasicNewOffset / 4, 
					size.x.value / 2 - BasicNewOffset / 10, 
					size.y.value, UI::RoundSize, window);

				//绘制边框
				static int BorderAlpha[2] = { 0,0 };

				if (BorderAlpha[0] > 0)
				{
					static Color BorderColor = UI::MainColor;
					BorderColor.a = BorderAlpha[0];
					XGraph::SetColor(BorderColor);

					static int lw = max(0, ScreenSize.x / 1000.0);
					XGraph::LineShape::SetLineWidth(lw);

					XGraph::SetColor(BorderColor);
					XGraph::RectangleShape::RoundRect(
						pos.x.value,
						pos.y.value + BasicNewOffset / 4,
						size.x.value / 2 - BasicNewOffset / 10,
						size.y.value, UI::RoundSize, window);
				}
				if (XMsg::MouseMsg::IsMouseIn(
					pos.x.value,
					pos.y.value + BasicNewOffset / 4,
					size.x.value / 2 - BasicNewOffset / 10,
					size.y.value) || Input[0].IsCin)
				{
					if (BorderAlpha[0] + 40 < 255) BorderAlpha[0] += 40;
					else BorderAlpha[0] = 255;
				}
				else
				{
					if (BorderAlpha[0] - 20 > 0) BorderAlpha[0] -= 20;
					else BorderAlpha[0] = 0;
				}

				if (BorderAlpha[1] > 0)
				{
					static Color BorderColor = UI::MainColor;
					BorderColor.a = BorderAlpha[1];
					XGraph::SetColor(BorderColor);

					static int lw = max(0, ScreenSize.x / 1000.0);
					XGraph::LineShape::SetLineWidth(lw);

					XGraph::SetColor(BorderColor);
					XGraph::RectangleShape::RoundRect(
						pos.x.value + size.x.value / 2 + BasicNewOffset / 10,
						pos.y.value + BasicNewOffset / 4,
						size.x.value / 2 - BasicNewOffset / 10,
						size.y.value, UI::RoundSize, window);
				}
				if (XMsg::MouseMsg::IsMouseIn(
					pos.x.value + size.x.value / 2 + BasicNewOffset / 10,
					pos.y.value + BasicNewOffset / 4,
					size.x.value / 2 - BasicNewOffset / 10,
					size.y.value) || Input[1].IsCin)
				{
					if (BorderAlpha[1] + 40 < 255) BorderAlpha[1] += 40;
					else BorderAlpha[1] = 255;
				}
				else
				{
					if (BorderAlpha[1] - 20 > 0) BorderAlpha[1] -= 20;
					else BorderAlpha[1] = 0;
				}

				Input[0].Draw(window, NewCreateProject.w);
				Input[1].Draw(window, NewCreateProject.h);
			}
#pragma endregion

			//绘制项目帧率
#pragma region MyRegion
			if (StartClockSub < 30)
			{
				static UI::InPutRectUI Input;

				static int FontSize = UI::FontSize;
				static Color FontColor = UD.IsDarkMode ? Color::White : Color::Black;

				static EV2 pos;
				static EV Alpha;

				static EV2 size;

				//初始化
				static bool init = false;
				if (!init || (NeedResizeAnimation && StartClockSub == 29))
				{
					init = true;

					pos.x.SetAnimationStartValue(WindowSize.x / 30);
					pos.y.SetAnimationStartValue(WindowSize.y / 6 + BasicNewOffset * 3.75 + UI::BasicOffset);
					pos.y.SetAnimation(WindowSize.y / 6 + BasicNewOffset * 3.75, 15);

					size.x.SetAnimationStartValue(WindowSize.x / 3);
					size.y.SetAnimationStartValue(ScreenSize.y / 30);

					//设置输入框

					Input.CurSpeed = 1;
					Input.CurColor = Input.TextColor = UD.IsDarkMode ? Color::White : Color::Black;

					Input.EnableClampMin = true;
					Input.nummin = 1;

					Alpha.SetAnimationStartValue(0);
					Alpha.SetAnimation(255, 15);
				}

				//位置适应
				if (XMsg::WindowMsg::IsWindowResize())
				{
					pos.x.SetAnimation(WindowSize.x / 30, 15);
					pos.y.SetAnimation(WindowSize.y / 6 + BasicNewOffset * 3.75, 15);

					size.x.SetAnimation(WindowSize.x / 3, 15);
					size.y.SetAnimation(ScreenSize.y / 30, 15);
				}

				Input.x = pos.x.value, Input.y = pos.y.value + BasicNewOffset / 4;
				Input.w = size.x.value, Input.h = ScreenSize.y / 30;
				Input.fx = Input.x + UI::BasicOffset / 2;
				Input.fy = Input.y + Input.h / 2;

				//更新动画
				pos.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				pos.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				size.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				size.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				Alpha.UpdateAnimation(XEase::EaseBasic::easeOut, 4);

				//绘制
				if (Alpha.IsAnimation()) FontColor.a = Alpha.value;
				else FontColor.a = 255;
				XText::SetFontConfig(FontColor, FontSize);
				XText::SetFontAdjust(ADJUST_LEFT, ADJUST_CENTER);
				XText::Xyprintf(pos.x.value + BasicNewOffset / 4, pos.y.value, L"项目帧率", window);

				//绘制输入框
				static Color FillColor = UI::FillColor;
				if (Alpha.IsAnimation()) FillColor.a = Alpha.value / 1.5;
				else FillColor.a = 255 / 1.5;
				XGraph::SetFillColor(FillColor);
				XGraph::RectangleShape::FillRoundRect_WithoutBorder(
					pos.x.value, pos.y.value + BasicNewOffset / 4, size.x.value, size.y.value, UI::RoundSize, window);

				//绘制边框
				static int BorderAlpha = 0;
				if (BorderAlpha > 0)
				{
					static Color BorderColor = UI::MainColor;
					BorderColor.a = BorderAlpha;
					XGraph::SetColor(BorderColor);

					static int lw = max(0, ScreenSize.x / 1000.0);
					XGraph::LineShape::SetLineWidth(lw);

					XGraph::SetColor(BorderColor);
					XGraph::RectangleShape::RoundRect(
						pos.x.value, pos.y.value + BasicNewOffset / 4, size.x.value, size.y.value, UI::RoundSize, window);
				}
				if (XMsg::MouseMsg::IsMouseIn(
					pos.x.value, pos.y.value + BasicNewOffset / 4, size.x.value, size.y.value) || Input.IsCin)
				{
					if (BorderAlpha + 40 < 255) BorderAlpha += 40;
					else BorderAlpha = 255;
				}
				else
				{
					if (BorderAlpha - 20 > 0) BorderAlpha -= 20;
					else BorderAlpha = 0;
				}

				Input.Draw(window, NewCreateProject.fps);
			}
#pragma endregion
		}

		//预设模板
#pragma region MyRegion

		struct Example
		{
			std::wstring Name;
			int x, y, fps;
			std::wstring Discription;
		};
		std::vector<Example> Examples = {
			// ===== 横屏 16:9（最常用）=====
			{L"横屏 4K 60帧",     3840, 2160, 60, L"超高清高帧率，适合专业录制、高质量回放，文件体积大"},
			{L"横屏 4K 30帧",     3840, 2160, 30, L"超高清，适合电影级录制、后期剪辑素材"},
			{L"横屏 2K 60帧",     2560, 1440, 60, L"高分辨率高帧率，适合游戏录制、运动画面"},
			{L"横屏 2K 30帧",     2560, 1440, 30, L"高分辨率，兼顾清晰度与体积，适合高清视频"},
			{L"横屏 1080P 60帧",  1920, 1080, 60, L"全高清高帧率，适合游戏、运动、流畅画面"},
			{L"横屏 1080P 30帧",  1920, 1080, 30, L"全高清标准帧率，最通用，适用于几乎所有需求"},
			{L"横屏 720P 60帧",   1280, 720,  60, L"高清高帧率，流畅优先，适合快速运动画面"},
			{L"横屏 720P 30帧",   1280, 720,  30, L"高清标准，兼容性极好，适合网络传输"},
			{L"横屏 480P 30帧",    854, 480,  30, L"标清，体积最小，适合弱网或低存储场景"},

			// ===== 竖屏 9:16（手机短视频）=====
			{L"竖屏 1080P 60帧",  1080, 1920, 60, L"竖屏全高清高帧率，适合短视频平台高质量"},
			{L"竖屏 1080P 30帧",  1080, 1920, 30, L"竖屏全高清，短视频平台最常用"},
			{L"竖屏 720P 30帧",    720, 1280, 30, L"竖屏高清，兼顾清晰度与上传速度"},
			{L"竖屏 480P 30帧",    480,  854, 30, L"竖屏标清，适合低带宽直播或上传"},

			// ===== 方形 1:1（社交平台）=====
			{L"方形 1080 30帧",   1080, 1080, 30, L"正方形视频，适合朋友圈等社交媒体"},
			{L"方形 720 30帧",     720,  720, 30, L"方形标清，社交分享体积小"},

			// ===== 特殊/兼容比例 =====
			{L"横屏 4:3 1024×768", 1024, 768, 30, L"传统4:3比例，适合老设备或教学录屏"},
			{L"横屏 16:10 1280×800",1280, 800, 30, L"16:10常见笔记本屏幕比例，适合屏幕录制"},
			{L"横屏 21:9 2560×1080",2560,1080,30, L"超宽屏电影比例，适合全景或电影感画面"},

			// ===== 低分辨率（直播推流/监控）=====
			{L"横屏 360P 30帧",    640, 360,  30, L"极低码率，适合直播推流测试或监控"},
			{L"横屏 240P 15帧",    320, 240,  15, L"超低带宽，仅用于兼容最差网络"},
		};

#pragma endregion

		void DrawExample()
		{
			using namespace std;
			using namespace xs;

			RenWin& window = MainWindow;

			//子计时器
			static int StartClockSub = 50;

			if (StartClockSub > 0) StartClockSub -= 1;
			if (NeedResizeAnimation && StartClock == 39) StartClockSub = 50;

			//绘制标题
#pragma region MyRegion
			if (StartClockSub < 50)
			{
				static int FontSize = UI::FontSize * 1.5;
				static Color FontColor = UD.IsDarkMode ? Color::White : Color::Black;

				static EV2 pos;
				static EV Alpha;

				//初始化
				static bool init = false;
				if (!init || (NeedResizeAnimation && StartClockSub == 49))
				{
					init = true;

					pos.x.SetAnimationStartValue(WindowSize.x / 2.2);
					pos.y.SetAnimationStartValue(WindowSize.y / 6 + UI::BasicOffset);
					pos.y.SetAnimation(WindowSize.y / 6, 15);

					Alpha.SetAnimationStartValue(0);
					Alpha.SetAnimation(255, 15);
				}

				//位置适应
				if (XMsg::WindowMsg::IsWindowResize())
				{
					pos.x.SetAnimation(WindowSize.x / 2.2, 15);
					pos.y.SetAnimation(WindowSize.y / 6, 15);
				}

				//更新动画
				pos.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				pos.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				Alpha.UpdateAnimation(XEase::EaseBasic::easeOut, 4);

				//绘制
				if (Alpha.IsAnimation()) FontColor.a = Alpha.value;
				else FontColor.a = 255;
				XText::SetFontConfig(FontColor, FontSize);
				XText::SetFontAdjust(ADJUST_LEFT, ADJUST_CENTER);
				XText::Xyprintf(pos.x.value, pos.y.value, L"预设项目配置", window);
			}
#pragma endregion

			//绘制模板
#pragma region MyRegion
			if(StartClockSub < 45)
			{
				static RenderTexture ExampleRt;

				static bool NeedRedraw = true;

				//动画
				static EV2 pos, size;
				static EV alpha;

				//边框Alpha
				static int BorderAlpha = 0;

				//初始化
				static bool init = false;
				if (!init || (NeedResizeAnimation && StartClockSub == 44))
				{
					init = true;

					NeedRedraw = true;

					//设置位置动画
					pos.x.SetAnimationStartValue(WindowSize.x / 2.2);
					pos.y.SetAnimationStartValue(WindowSize.y / 5 + UI::BasicOffset);
					pos.y.SetAnimation(WindowSize.y / 5, 15);

					//设置大小动画
					size.x.SetAnimationStartValue(WindowSize.x / 2);
					size.y.SetAnimationStartValue(WindowSize.y * 0.7);

					//设置透明度
					alpha.SetAnimationStartValue(0);
					alpha.SetAnimation(255, 15);
				}

				//窗口变化时重设位置与大小
				if (XMsg::WindowMsg::IsWindowResize())
				{
					//设置位置动画
					pos.x.SetAnimation(WindowSize.x / 2.2, 15);
					pos.y.SetAnimation(WindowSize.y / 5, 15);

					//设置大小动画
					size.x.SetAnimation(WindowSize.x / 2, 15);
					size.y.SetAnimation(WindowSize.y * 0.7, 15);
				}

				if (!NeedRedraw)
				{
					NeedRedraw = UI::IsAnimations(size.x, size.y);
				}

				size.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				size.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				pos.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				pos.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				alpha.UpdateAnimation(XEase::EaseBasic::easeOut, 2);

				//滚轮
				static int Wheel = size.y.value / 50;
				static int WheelSpeed = 0;
				static int TempWheel = 0;
				if (XMsg::MouseMsg::IsWheel())
				{
					WheelSpeed = XMsg::MouseMsg::GetMouseWheel() / 7;
					Wheel += WheelSpeed;
				}
				if (abs(WheelSpeed) > 2)
				{
					Wheel += WheelSpeed;
					WheelSpeed *= 0.8;
				}
				else
				{
					WheelSpeed = 0;
				}

				//滑动条
				static int ProjectChooseSizeH = ScreenSize.y / 15;
				int WheelMax = size.y.value / 50;
				int WheelMin = -(int)(Examples.size() - 5) * ProjectChooseSizeH;
				//滑动条宽度
				static EV ScrollLineW;
				//滑动条计时
				static int ScrollClock = 0;

				//滚轮钳制
				Wheel = max(Wheel, WheelMin);
				Wheel = min(Wheel, WheelMax);

				//滑动条计算
				int WheelTotal = WheelMax - WheelMin;
				float WheelPos = (WheelMax - Wheel) / (float)WheelTotal;

				//坐标检测并拖动
				if (XMsg::MouseMsg::IsMouseIn(pos.x.value + size.x.value * 0.98, pos.y.value, size.x.value * 0.04, size.y.value))
				{
					if (XMsg::KeyMsg::Keystate(VK::MouseLeft))
					{
						int MousePosY = XMsg::MouseMsg::GetMousePosWindow().y;

						MousePosY -= pos.y.value;
						MousePosY -= size.y.value * 0.05;

						float NewPos = MousePosY / float(size.y.value * 0.9);
						Wheel = WheelMax - NewPos * WheelTotal;

						NeedRedraw = true;
					}
				}

				//重绘检测
				if (TempWheel != Wheel)
				{
					TempWheel = Wheel;
					if (ScrollClock == 0)
					{
						ScrollLineW.SetAnimation(max(3, ScreenSize.x / 300), 15);
					}
					ScrollClock = 60;
					NeedRedraw = true;
				}
				if (ScrollLineW.IsAnimation()) NeedRedraw = true;

				//滑动条自动收缩
				if (ScrollClock > 0)ScrollClock -= 1;
				if (ScrollClock == 1)
				{
					ScrollLineW.SetAnimation(max(1, ScreenSize.x / 1000), 15);
				}

				static int MouseInIndex = -1;

				//重绘
				if (NeedRedraw)
				{
					int NewW = size.x.value + 2, NewH = size.y.value + 2;
					if (ExampleRt.resize({ unsigned int(NewW),unsigned int(NewH) }))
					{
						NeedRedraw = false;

						static Color ClearColor = UD.IsDarkMode ? Color(0, 0, 0, 0) : Color(255, 255, 255, 0);
						ExampleRt.clear(ClearColor);

						//绘制底色
						XGraph::SetFillColor(UI::FillColor);
						XGraph::RectangleShape::FillRoundRect_WithoutBorder(1, 1, size.x.value, size.y.value, UI::RoundSize, ExampleRt);

						//绘制滑动条
						static bool ScrollLineInit = false;
						if (!ScrollLineInit)
						{
							ScrollLineInit = true;
							ScrollLineW.SetAnimationStartValue(max(1, ScreenSize.x / 1000));
						}
						ScrollLineW.UpdateAnimation(XEase::EaseBasic::easeOut, 4);

						static Color ScrollColor = Color(150, 150, 150);
						XGraph::LineShape::SetLineWidth(ScrollLineW.value);
						int y1 = max(size.y.value * 0.05, size.y.value * WheelPos - size.y.value * 0.15);
						int y2 = min(size.y.value * 0.95, size.y.value * WheelPos + size.y.value * 0.15);
						XGraph::LineShape::Line(size.x.value * 0.99, y1,
							size.x.value * 0.99, y2, ExampleRt);


						static IMAGE ProjectIcon;

						//初始化图标
						static bool Init = false;
						if (!Init)
						{
							XImage::NewImage(ProjectIcon, AppPath::ImgPath / L"NewProject" / L"Project.dll");

							Init = true;
						}

						for (int i = 0; i < Examples.size(); i++)
						{
							auto& it = Examples[i];

							int w = size.x.value;
							static int h = ProjectChooseSizeH;

							//计算坐标
							int x = 0, y = Wheel + i * h;

							//排除绘制
							if (y + h < 0) continue;
							if (y > size.y.value) break;

							if (XMsg::MouseMsg::IsMouseIn(pos.x.value + x, pos.y.value + y, w * 0.95, h))
							{
								static Color FillColor = UD.IsDarkMode ? Color(70, 70, 70, 170) : Color(200, 200, 200, 170);
								XGraph::SetFillColor(FillColor);
								XGraph::RectangleShape::FillRoundRect_WithoutBorder(x + w / 50, y + h / 50, w * 0.96, h * 0.96, UI::RoundSize, ExampleRt);

								MouseInIndex = i;
							}
							else MouseInIndex = -1;
							//选择标记
							if (NewCreateProject.fps == Examples[i].fps &&
								NewCreateProject.w == Examples[i].x &&
								NewCreateProject.h == Examples[i].y)
							{
								static Color FillColor = UD.IsDarkMode ? Color(70, 70, 70, 170) : Color(200, 200, 200, 170);
								XGraph::SetFillColor(FillColor);
								XGraph::RectangleShape::FillRoundRect_WithoutBorder(x + w / 50, y + h / 50, w * 0.96, h * 0.96, UI::RoundSize, ExampleRt);
								static int lw = max(1, ScreenSize.x / 1000);
								XGraph::LineShape::SetLineWidth(lw);
								XGraph::SetFillColor(UI::MainColor);
								XGraph::RectangleShape::RoundRect(x + w / 50, y + h / 50, w * 0.96, h * 0.96, UI::RoundSize, ExampleRt);
							}

							//绘制
							static float Scale = WindowSize.x / 25 / 512.0;
							XImage::PutScaleImage(ProjectIcon, x + w / 15, y + h / 2, Scale, Scale, ExampleRt, 0.5, 0.5);

							static int FontSize = UI::FontSize;
							static Color FontColor = UD.IsDarkMode ? Color::White : Color::Black;
							XText::SetFontConfig(FontColor, FontSize);
							XText::SetFontAdjust(ADJUST_LEFT, ADJUST_CENTER);
							XText::Xyprintf(x + w / 8, y + h / 2.3, it.Name, ExampleRt);

							XText::SetFontConfig(Color(150, 150, 150), FontSize * 0.9);
							XText::SetFontAdjust(ADJUST_LEFT, ADJUST_BOTTOM);
							XText::Xyprintf(x + w / 8, y + h / 1.3, it.Discription, ExampleRt);

							XText::SetFontConfig(FontColor, FontSize * 0.9);
							XText::SetFontAdjust(ADJUST_RIGHT, ADJUST_CENTER);
							XText::Xyprintf(x + w * 0.9, y + h / 2, to_wstring(it.x) + L" x " + to_wstring(it.y) + L" " + to_wstring(it.fps) + L"fps", ExampleRt);
						}

						ExampleRt.display();

					}

					
				}

				//绘制纹理
				Sprite s(ExampleRt.getTexture());
				s.setPosition({ float(pos.x.value - 1),float(pos.y.value - 1) });
				if (alpha.IsAnimation()) s.setColor(Color(255, 255, 255, alpha.value));
				else s.setColor(Color::White);
				window.draw(s);

				//绘制边框
				if (BorderAlpha > 0)
				{
					Color BorderColor = UI::MainColor;
					BorderColor.a = BorderAlpha;
					XGraph::SetColor(BorderColor);
					static int lw = max(1, ScreenSize.x / 1000);
					XGraph::LineShape::SetLineWidth(lw);

					XGraph::RectangleShape::RoundRect(pos.x.value, pos.y.value, size.x.value, size.y.value, UI::RoundSize, window);
				}

				//消息处理
				if (XMsg::MouseMsg::IsMouseIn(pos.x.value, pos.y.value, size.x.value, size.y.value))
				{
					if (BorderAlpha + 40 < 255) BorderAlpha += 40;
					else BorderAlpha = 255;

					if (XMsg::MouseMsg::IsMouseMove())
					{
						NeedRedraw = true;
					}

					//左键替换当前
					if (XMsg::MouseMsg::IsMouseDown(VK::MouseLeft) && MouseInIndex > -1)
					{
						NewCreateProject.fps = Examples[MouseInIndex].fps;
						NewCreateProject.w = Examples[MouseInIndex].x;
						NewCreateProject.h = Examples[MouseInIndex].y;

						NeedRedraw = true;
					}
				}
				else
				{
					if (BorderAlpha - 20 > 0) BorderAlpha -= 20;
					else BorderAlpha = 0;
				}
			}
#pragma endregion

		}

		void DrawTips()
		{
			using namespace xs;
			using namespace std;

			RenWin& window = MainWindow;

			static EV2 pos;
			static EV Alpha;
			static bool Init = false;
			if (!Init || (NeedResizeAnimation && StartClock == 24))
			{
				Init = true;

				pos.x.SetAnimationStartValue(WindowSize.x / 30);
				pos.y.SetAnimationStartValue(WindowSize.y / 6 + ScreenSize.y * 0.33 + UI::BasicOffset);
				pos.y.SetAnimation(WindowSize.y / 6 + ScreenSize.y * 0.33,15);
				Alpha.SetAnimationStartValue(0);
				Alpha.SetAnimation(255, 15);
			}

			//位置适应
			if (XMsg::WindowMsg::IsWindowResize())
			{
				pos.x.SetAnimation(WindowSize.x / 30, 15);
				pos.y.SetAnimation(WindowSize.y / 6 + ScreenSize.y * 0.33, 15);
			}

			pos.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
			pos.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
			Alpha.UpdateAnimation(XEase::EaseBasic::easeOut, 4);

			static int FontSize = UI::FontSize;
			static Color FontColor = UD.IsDarkMode ? Color::White : Color::Black;
			if (Alpha.IsAnimation()) FontColor.a = Alpha.value;
			else FontColor.a = 255;
			XText::SetFontConfig(FontColor, FontSize);
			XText::SetFontAdjust(ADJUST_LEFT, ADJUST_CENTER);
			XText::Xyprintf(pos.x.value, pos.y.value, L"此项目将会在：",window);
			XText::Xyprintf(
				pos.x.value, pos.y.value + UI::BasicOffset, 
				L"\"" + 
				TrimMiddle((NewCreateProject.ProjectPath / NewCreateProject.ProjectName).wstring(),WindowSize.x / 30) 
				+ L"\"中创建", window);

			vector<wstring> Warn;
			if (NewCreateProject.w > ScreenSize.x || NewCreateProject.h > ScreenSize.y)
			{
				Warn.push_back(L"当前项目的分辨率大于设备的分辨率");
			}
			if (NewCreateProject.fps > 60)
			{
				Warn.push_back(L"当前项目的帧率过高");
			}
			if (NewCreateProject.fps < 10)
			{
				Warn.push_back(L"当前项目的帧率过低");
			}
			if (!Warn.empty())
			{
				if (Alpha.IsAnimation()) XText::SetFontConfig(Color(255,100,100,Alpha.value), FontSize);
				else XText::SetFontConfig(Color(255,100,100), FontSize);
				
				XText::Xyprintf(
					pos.x.value, pos.y.value + UI::BasicOffset * 2,
					L"警告：", window);

				for (int i = 0; i < Warn.size(); i++)
				{
					XText::Xyprintf(
						pos.x.value, pos.y.value + UI::BasicOffset * (3 + i),
						Warn[i], window);
				}
			}
		}
	}

	void Enter()
	{
		RenWin& window = MainWindow;

		NewCreateProject = AnimaProject();

		using namespace xs;
		using namespace std;

		StartClock = 50;

		XWindow::SetTitle(window, "Anima Studio - 新建项目");

		NewProjectUI::NeedResizeAnimation = true;
		NeedReturnToMain = false;

		while (XMsg::IsOpen(window))
		{
			XWindow::DelayFps(window, 30);
			WindowSize = XWindow::GetWindowSize(window);

			CanCreate = !NewCreateProject.ProjectName.empty() && filesystem::exists(NewCreateProject.ProjectPath);

			//绘制背景
			static Color BackColor = UD.IsDarkMode ? Color(30, 30, 30, 100) : Color(255, 255, 255, 30);
			XGraph::SetFillColor(BackColor);
			XGraph::RectangleShape::FillRect_WithoutBorder(0, 0, WindowSize.x, WindowSize.y, window);

			if (NeedReturnToMain) break;

			if (StartClock > 0) StartClock -= 1;
			if (StartClock < 50) NewProjectUI::DrawTitle();
			if (StartClock < 45) NewProjectUI::DrawMySelfProject();
			if (StartClock < 40) NewProjectUI::DrawExample();
			if (StartClock < 30) NewProjectUI::DrawButtom();
			if (StartClock < 25) NewProjectUI::DrawTips();

			if(StartClock == 0) NewProjectUI::NeedResizeAnimation = false;
		}
	}
}