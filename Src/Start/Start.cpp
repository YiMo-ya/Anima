#include "Start.h"

namespace Start
{
	namespace StartUI
	{
		using namespace xs;

		void DrawHistory()
		{
			RenWin& window = MainWindow;

			static RenderTexture HistoryRt;

			static bool NeedRedraw = true;

			//动画
			static EV2 pos, size;
			static EV alpha;

			//初始化
			static bool init = false;
			if (!init)
			{
				init = true;

				//设置位置动画
				pos.x.SetAnimationStartValue(WindowSize.x / 50);
				pos.y.SetAnimationStartValue(WindowSize.y / 2);
				pos.y.SetAnimation(WindowSize.y / 5, 15);

				//设置大小动画
				size.x.SetAnimationStartValue(WindowSize.x / 1.7);
				size.y.SetAnimationStartValue(WindowSize.y * 0.7);

				//设置透明度
				alpha.SetAnimation(255, 15);
			}

			//窗口变化时重设位置与大小
			if (XMsg::WindowMsg::IsWindowResize())
			{
				//设置位置动画
				pos.x.SetAnimation(WindowSize.x / 50,15);
				pos.y.SetAnimation(WindowSize.y / 5, 15);

				//设置大小动画
				size.x.SetAnimation(WindowSize.x / 1.7,15);
				size.y.SetAnimation(WindowSize.y * 0.7,15);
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
				if (HistoryRt.resize({ unsigned int(size.x.value + 2),unsigned int(size.y.value + 2) }))
				{
					static Color ClearColor = UD.IsDarkMode ? Color(0, 0, 0, 0) : Color(255, 255, 255, 0);
					HistoryRt.clear(ClearColor);
					//HistoryRt.clear(Color::Red);

					XGraph::SetFillColor(Color::Black);
					XGraph::RectangleShape::FillRoundRect(1,1,100,100, 5, HistoryRt);

					HistoryRt.display();	

					NeedRedraw = false;
				}
				
				
			}

			XGraph::SetColor(UI::MainColor);
			XGraph::SetFillColor(UI::FillColor);
			static int lw = ScreenSize.x / 1000;
			XGraph::LineShape::SetLineWidth(lw);
			XGraph::RectangleShape::FillRoundRect(pos.x.value, pos.y.value, size.x.value, size.y.value, UI::RoundSize, MainWindow);

			//绘制纹理
			Sprite s(HistoryRt.getTexture());
			s.setPosition({ float(pos.x.value - 1),float(pos.y.value - 1) });
			s.setColor(Color(255, 255, 255, alpha.value));
			window.draw(s);
		}

		void DrawSearch()
		{

		}

		void DrawMenu()
		{

		}
	}

	void Enter()
	{
		RenWin& window = MainWindow;

		using namespace xs;
		using namespace std;

		while (XMsg::IsOpen(window))
		{
			XWindow::DelayFps(window, 30);
			WindowSize = XWindow::GetWindowSize(window);

			//绘制背景
			static Color BackColor = UD.IsDarkMode ? Color(30, 30, 30, 100) : Color(255, 255, 255, 30);
			XGraph::SetFillColor(BackColor);
			XGraph::RectangleShape::FillRect_WithoutBorder(0, 0, WindowSize.x, WindowSize.y, window);

			StartUI::DrawHistory();
		}
	}
}