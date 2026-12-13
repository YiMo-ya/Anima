#include "NewProject.h"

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
				pos.y.SetAnimationStartValue(WindowSize.y / 15);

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
			if (!init || (NeedResizeAnimation && StartClock == 39))
			{
				init = true;

				pos[0].x.SetAnimationStartValue(WindowSize.x - w * 2.2);
				pos[0].y.SetAnimationStartValue(WindowSize.y - h * 1.5 + UI::BasicOffset);
				pos[0].y.SetAnimation(WindowSize.y - h * 1.5,15);
				pos[1].x.SetAnimationStartValue(WindowSize.x - w * 1.1);
				pos[1].y.SetAnimationStartValue(WindowSize.y - h * 1.5 + UI::BasicOffset);
				pos[1].y.SetAnimation(WindowSize.y - h * 1.5,15);
			}

			//坐标适应
			if (XMsg::WindowMsg::IsWindowResize())
			{
				pos[0].x.SetAnimation(WindowSize.x - w * 2.2,15);
				pos[0].y.SetAnimation(WindowSize.y - h * 1.5, 15);
				pos[1].x.SetAnimation(WindowSize.x - w * 1.1,15);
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

			//绘制按钮
			XGraph::SetFillColor(Color(150, 150, 150));
			XGraph::RectangleShape::FillRoundRect_WithoutBorder(pos[0].x.value, pos[0].y.value, w, h, UI::RoundSize, window);
			XGraph::SetFillColor(UI::MainColor);
			XGraph::RectangleShape::FillRoundRect_WithoutBorder(pos[1].x.value, pos[1].y.value, w, h, UI::RoundSize, window);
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
				if (XMsg::MouseMsg::IsMouseIn(pos[0].x.value, pos[0].y.value, w, h))
				{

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

					pos.x.SetAnimationStartValue(WindowSize.x / 50);
					pos.y.SetAnimationStartValue(WindowSize.y / 6 + UI::BasicOffset);
					pos.y.SetAnimation(WindowSize.y / 6,15);

					Alpha.SetAnimationStartValue(0);
					Alpha.SetAnimation(255, 15);
				}

				//位置适应
				if (XMsg::WindowMsg::IsWindowResize())
				{
					pos.x.SetAnimation(WindowSize.x / 50,15);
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
				static int FontSize = UI::FontSize * 1.3;
				static Color FontColor = UD.IsDarkMode ? Color::White : Color::Black;

				static EV2 pos;
				static EV Alpha;

				static EV2 size;

				//初始化
				static bool init = false;
				if (!init || (NeedResizeAnimation && StartClockSub == 44))
				{
					init = true;

					pos.x.SetAnimationStartValue(WindowSize.x / 50);
					pos.y.SetAnimationStartValue(WindowSize.y / 6 + BasicNewOffset * 0.75 + UI::BasicOffset);
					pos.y.SetAnimation(WindowSize.y / 6 + BasicNewOffset * 0.75, 15);

					size.x.SetAnimationStartValue(WindowSize.x / 3);
					size.y.SetAnimationStartValue(ScreenSize.y / 30);

					Alpha.SetAnimationStartValue(0);
					Alpha.SetAnimation(255, 15);
				}

				//位置适应
				if (XMsg::WindowMsg::IsWindowResize())
				{
					pos.x.SetAnimation(WindowSize.x / 50, 15);
					pos.y.SetAnimation(WindowSize.y / 6 + BasicNewOffset * 0.75, 15);

					size.x.SetAnimation(WindowSize.x / 3,15);
					size.y.SetAnimation(ScreenSize.y / 30,15);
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
				XText::Xyprintf(pos.x.value + BasicNewOffset / 4, pos.y.value, L"项目名称", window);

				//绘制输入框
				static Color FillColor = UI::FillColor;
				if(Alpha.IsAnimation()) FillColor.a = Alpha.value / 1.5;
				else FillColor.a = 255 / 1.5;
				XGraph::SetFillColor(FillColor);
				XGraph::RectangleShape::FillRoundRect_WithoutBorder(
					pos.x.value, pos.y.value + BasicNewOffset / 4, size.x.value, size.y.value,UI::RoundSize, window);
			}
#pragma endregion

			//绘制项目位置
#pragma region MyRegion
			if (StartClockSub < 40)
			{
				static int FontSize = UI::FontSize * 1.3;
				static Color FontColor = UD.IsDarkMode ? Color::White : Color::Black;

				static EV2 pos;
				static EV Alpha;

				static EV2 size;

				//初始化
				static bool init = false;
				if (!init || (NeedResizeAnimation && StartClockSub == 39))
				{
					init = true;

					pos.x.SetAnimationStartValue(WindowSize.x / 50);
					pos.y.SetAnimationStartValue(WindowSize.y / 6 + BasicNewOffset * 2 + UI::BasicOffset);
					pos.y.SetAnimation(WindowSize.y / 6 + BasicNewOffset * 2, 15);

					size.x.SetAnimationStartValue(WindowSize.x / 3);
					size.y.SetAnimationStartValue(ScreenSize.y / 30);

					Alpha.SetAnimationStartValue(0);
					Alpha.SetAnimation(255, 15);
				}

				//位置适应
				if (XMsg::WindowMsg::IsWindowResize())
				{
					pos.x.SetAnimation(WindowSize.x / 50, 15);
					pos.y.SetAnimation(WindowSize.y / 6 + BasicNewOffset * 2, 15);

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
			}
#pragma endregion
		}
	}

	void Enter()
	{
		RenWin& window = MainWindow;

		using namespace xs;
		using namespace std;

		StartClock = 50;

		XWindow::SetTitle(window, "Anima - 新建项目");

		NewProjectUI::NeedResizeAnimation = true;
		NeedReturnToMain = false;

		while (XMsg::IsOpen(window))
		{
			XWindow::DelayFps(window, 30);
			WindowSize = XWindow::GetWindowSize(window);

			//绘制背景
			static Color BackColor = UD.IsDarkMode ? Color(30, 30, 30, 100) : Color(255, 255, 255, 30);
			XGraph::SetFillColor(BackColor);
			XGraph::RectangleShape::FillRect_WithoutBorder(0, 0, WindowSize.x, WindowSize.y, window);

			if (NeedReturnToMain) break;

			if (StartClock > 0) StartClock -= 1;
			if (StartClock < 50) NewProjectUI::DrawTitle();
			if (StartClock < 45) NewProjectUI::DrawMySelfProject();
			if (StartClock < 40) NewProjectUI::DrawButtom();

			if(StartClock == 0) NewProjectUI::NeedResizeAnimation = false;
		}
	}
}