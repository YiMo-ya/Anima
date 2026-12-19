#include "NewProject.h"
#include "ProjectManager/ProjectManager.h"
#include "UI/UI.h"

AnimaProject NewCreateProject;

bool CanCreate = true;

namespace NewProject
{
	static bool NeedReturnToMain = false;
	int StartClock = 50;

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

				XText::SetFontAdjust(ADJUST_LEFT, ADJUST_CENTER);
				XText::Xyprintf(
					pos.x.value + UI::BasicOffset / 2,
					pos.y.value + BasicNewOffset / 4 + size.y.value / 2,
					NewCreateProject.ProjectPath.wstring(), window);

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
				static RenderTexture HistoryRt;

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

				//重绘
				if (NeedRedraw)
				{
					int NewW = size.x.value + 2, NewH = size.y.value + 2;
					if (HistoryRt.resize({ unsigned int(NewW),unsigned int(NewH) }))
					{
						static Color ClearColor = UD.IsDarkMode ? Color(0, 0, 0, 0) : Color(255, 255, 255, 0);
						HistoryRt.clear(ClearColor);

						//绘制底色
						XGraph::SetFillColor(UI::FillColor);
						XGraph::RectangleShape::FillRoundRect_WithoutBorder(1, 1, size.x.value, size.y.value, UI::RoundSize, HistoryRt);

						HistoryRt.display();

					}

					NeedRedraw = false;
				}

				//绘制纹理
				Sprite s(HistoryRt.getTexture());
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
				}
				else
				{
					if (BorderAlpha - 20 > 0) BorderAlpha -= 20;
					else BorderAlpha = 0;
				}
			}
#pragma endregion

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

			if(StartClock == 0) NewProjectUI::NeedResizeAnimation = false;
		}
	}
}