#include "Start.h"

namespace Start
{
	static std::wstring Title = L"开始";

	static int BasicOffset;

	namespace StartUI
	{
		using namespace xs;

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
			if (!init)
			{
				init = true;

				pos.x.SetAnimationStartValue(WindowSize.x / 50);
				pos.y.SetAnimationStartValue(WindowSize.y / 15 + BasicOffset);
				pos.y.SetAnimation(WindowSize.y / 15, 15);

				LineX.SetAnimationStartValue(WindowSize.x / 8);
				LineX2.SetAnimationStartValue(WindowSize.x / 8);
				LineX2.SetAnimation(WindowSize.x * 0.95,15);
			}

			if (XMsg::WindowMsg::IsWindowResize())
			{
				pos.x.SetAnimation(WindowSize.x / 50, 15);
				pos.y.SetAnimation(WindowSize.y / 15, 15);

				LineX.SetAnimation(WindowSize.x / 8,15);
				LineX2.SetAnimation(WindowSize.x * 0.95,15);
			}

			pos.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
			pos.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
			LineX.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
			LineX2.UpdateAnimation(XEase::EaseBasic::easeOut, 4);

			static Color FontColor = UD.IsDarkMode ? Color::White : Color::Black;
			static int FontSize = UI::FontSize * 3;
			if (alpha.IsAnimation()) FontColor.a = alpha.value;
			else FontColor.a = 255;
			XText::SetFontConfig(FontColor, FontSize);
			XText::SetFontAdjust(ADJUST_LEFT, ADJUST_CENTER);

			XText::Xyprintf(pos.x.value, pos.y.value, L"开始", window);

			XGraph::SetColor(UI::MainColor);
			static int lw = ScreenSize.x / 500;
			XGraph::LineShape::SetLineWidth(lw);
			XGraph::LineShape::Line(LineX.value, pos.y.value, LineX2.value, pos.y.value, window);
		}

		void DrawHistory()
		{
			RenWin& window = MainWindow;

			static RenderTexture HistoryRt;

			static bool NeedRedraw = true;

			//动画
			static EV2 pos, size;
			static EV alpha;

			//边框Alpha
			static int BorderAlpha = 0;

			//初始化
			static bool init = false;
			if (!init)
			{
				init = true;

				//设置位置动画
				pos.x.SetAnimationStartValue(WindowSize.x / 50);
				pos.y.SetAnimationStartValue(WindowSize.y / 5 + BasicOffset);
				pos.y.SetAnimation(WindowSize.y / 5, 15);

				//设置大小动画
				size.x.SetAnimationStartValue(WindowSize.x / 1.5);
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
				size.x.SetAnimation(WindowSize.x / 1.5,15);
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
				int NewW = size.x.value + 2, NewH = size.y.value + 2;
				if (HistoryRt.resize({ unsigned int(NewW),unsigned int(NewH) }))
				{
					static Color ClearColor = UD.IsDarkMode ? Color(0, 0, 0, 0) : Color(255, 255, 255, 0);
					HistoryRt.clear(ClearColor);

					//绘制底色
					XGraph::SetFillColor(UI::FillColor);
					XGraph::RectangleShape::FillRoundRect_WithoutBorder(1,1, size.x.value, size.y.value, UI::RoundSize, HistoryRt);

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
			if(BorderAlpha > 0)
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

		void DrawSearch()
		{
			using namespace std;
			using namespace xs;

			RenWin& window = MainWindow;

			static RenderTexture SearchRt;

			static bool NeedRedraw = true;

			//动画
			static EV2 size, pos;
			static EV alpha;

			//边框alpha
			static int BorderAlpha = 0;

			//初始化
			static bool init = false;
			if (!init)
			{
				init = true;

				//设置大小动画
				size.x.SetAnimationStartValue(WindowSize.x / 1.5);
				size.y.SetAnimationStartValue(WindowSize.y / 25);

				//设置位置动画
				pos.x.SetAnimationStartValue(WindowSize.x / 50);
				pos.y.SetAnimationStartValue(WindowSize.y / 7 + BasicOffset);
				pos.y.SetAnimation(WindowSize.y / 7,15);

				//设置透明度动画
				alpha.SetAnimation(255, 15);
			}

			//窗口变化时重设位置与大小
			if (XMsg::WindowMsg::IsWindowResize())
			{
				//设置位置动画
				pos.x.SetAnimation(WindowSize.x / 50, 15);
				pos.y.SetAnimation(WindowSize.y / 7, 15);

				//设置大小动画
				size.x.SetAnimation(WindowSize.x / 1.5, 15);
				size.y.SetAnimation(WindowSize.y / 25, 15);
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
				if (SearchRt.resize({ unsigned int(NewW),unsigned int(NewH) }))
				{
					static Color ClearColor = UD.IsDarkMode ? Color(0, 0, 0, 0) : Color(255, 255, 255, 0);
					SearchRt.clear(ClearColor);

					XGraph::SetFillColor(UI::FillColor);
					XGraph::RectangleShape::FillRoundRect_WithoutBorder(1, 1, size.x.value, size.y.value, UI::RoundSize, SearchRt);

					SearchRt.display();

				}

				NeedRedraw = false;
			}

			//绘制纹理
			Sprite s(SearchRt.getTexture());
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

		void DrawMenu()
		{
			using namespace std;
			using namespace xs;

			bool NeedRedraw = true;

			RenWin& window = MainWindow;

			static RenderTexture MenuRt;
			static wstring MenuText[3] = { L"新建项目",L"打开项目",L"设置" };

			//图标
			static IMAGE Icon[3];
			//动画
			static EV2 pos[3],size,totalpos;
			static EV alpha[3];
			static int BackAlpha[3] = { 0,0,0 };

			//初始化
			static bool init = false;
			if (!init)
			{
				init = true;

				filesystem::path ImagePath = AppPath::ImgPath / L"Start";
				wstring FileName[3] = { L"New.dll",L"Open.dll",L"Set.dll" };

				for (int i = 0; i < 3; i++)
				{
					//加载图像
					XImage::NewImage(Icon[i], ImagePath / FileName[i]);

					//设置位置动画
					pos[i].x.SetAnimationStartValue(BasicOffset * 4);
					pos[i].y.SetAnimationStartValue(BasicOffset * 2 + BasicOffset * 2 * i);
					pos[i].y.SetAnimation(BasicOffset + BasicOffset * 2 * i, 15);

					//设置透明度
					alpha[i].SetAnimation(255, 15);
				}

				totalpos.x.SetAnimationStartValue(WindowSize.x * 0.7);
				totalpos.y.SetAnimationStartValue(WindowSize.y / 5);

				size.x.SetAnimationStartValue(WindowSize.x * 0.2);
				size.y.SetAnimationStartValue(WindowSize.y / 2);
			}

			//位置大小调整
			if (XMsg::WindowMsg::IsWindowResize())
			{
				size.x.SetAnimation(WindowSize.x * 0.2,15);
				size.y.SetAnimation(WindowSize.y / 2,15);

				totalpos.x.SetAnimation(WindowSize.x * 0.7,15);
				totalpos.y.SetAnimation(WindowSize.y / 5,15);
			}

			if (!NeedRedraw)
			{
				NeedRedraw = UI::IsAnimations(
					pos[0].x, pos[0].y, 
					pos[1].x, pos[1].y, 
					pos[2].x, pos[2].y,
					size.x, size.y);
			}

			//更新动画
			for (int i = 0; i < 3; i++)
			{
				if (i == 0)
				{
					pos[i].x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
					pos[i].y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
					alpha[i].UpdateAnimation(XEase::EaseBasic::easeOut, 4);
				}
				else
				{
					if (pos[i - 1].y.frame > 2)
					{
						pos[i].x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
						pos[i].y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
						alpha[i].UpdateAnimation(XEase::EaseBasic::easeOut, 4);
					}
				}
			}
			totalpos.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
			totalpos.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);

			//重绘
			if (NeedRedraw)
			{
				if (MenuRt.resize({ unsigned int(size.x.value + 2),unsigned int(size.y.value + 2) }))
				{
					static Color ClearColor = UD.IsDarkMode ? Color(0, 0, 0, 0) : Color(255, 255, 255, 0);
					MenuRt.clear(ClearColor);

					//绘制文字
					static Color FontColor = UD.IsDarkMode ? Color::White : Color::Black;
					static int FontSize = UI::FontSize * 1.2;
					XText::SetFontAdjust(ADJUST_LEFT, ADJUST_CENTER);
					for (int i = 0; i < 3; i++)
					{
						if (alpha[i].IsAnimation()) FontColor.a = alpha[i].value;
						else FontColor.a = 255;
						XText::SetFontConfig(FontColor, FontSize);

						XText::Xyprintf(1 + pos[i].x.value, 1 + pos[i].y.value, MenuText[i], MenuRt);
					}

					//绘制图标
					static float Scale = ScreenSize.x / 50.0 / 512.0;
					for (int i = 0; i < 3; i++)
					{
						if (alpha[i].IsAnimation()) Icon[i].color.a = alpha[i].value;
						else Icon[i].color.a = 255;

						XImage::PutScaleImage(Icon[i], 1 + BasicOffset * 3, 1 + pos[i].y.value, Scale, Scale, MenuRt,0.5,0.5);
					}

					MenuRt.display();
				}
			}

			//背景绘制
			for (int i = 0; i < 3; i++)
			{
				static int H = BasicOffset * 1.8;
				if (BackAlpha[i] > 0)
				{
					static Color FillColor = UD.IsDarkMode ? Color(30, 30, 30) : Color(255, 255, 255);
					FillColor.a = BackAlpha[i];
					XGraph::SetFillColor(FillColor);
					XGraph::RectangleShape::FillRoundRect_WithoutBorder(
						totalpos.x.value + size.x.value * 0.2, totalpos.y.value + pos[i].y.value - H / 2,
						size.x.value * 0.6, H,
						UI::RoundSize, window);
				}
			}

			//绘制纹理
			Sprite s(MenuRt.getTexture());
			s.setPosition({ float(totalpos.x.value - 1),float(totalpos.y.value - 1) });
			window.draw(s);

			//消息处理
			for (int i = 0; i < 3; i++)
			{
				static int H = BasicOffset * 1.8;
				if (XMsg::MouseMsg::IsMouseIn(
					totalpos.x.value, totalpos.y.value + pos[i].y.value - H / 2,
					size.x.value, H))
				{
					if (BackAlpha[i] + 40 < 100) BackAlpha[i] += 40;
					else BackAlpha[i] = 100;
				}
				else
				{
					if (BackAlpha[i] - 20 > 0) BackAlpha[i] -= 20;
					else BackAlpha[i] = 0;
				}
			}

			
		}

	}

	void Enter()
	{
		RenWin& window = MainWindow;

		using namespace xs;
		using namespace std;

		int StartClock = 50;

		//设置基本偏移
		WindowSize = XWindow::GetWindowSize(window);
		BasicOffset = WindowSize.x / 50;

		XWindow::SetTitle(window, "Anima - 开始");

		while (XMsg::IsOpen(window))
		{
			XWindow::DelayFps(window, 30);
			WindowSize = XWindow::GetWindowSize(window);

			//绘制背景
			static Color BackColor = UD.IsDarkMode ? Color(30, 30, 30, 100) : Color(255, 255, 255, 30);
			XGraph::SetFillColor(BackColor);
			XGraph::RectangleShape::FillRect_WithoutBorder(0, 0, WindowSize.x, WindowSize.y, window);

			if (StartClock > 0) StartClock -= 1;
			if(StartClock < 50) StartUI::DrawTitle();
			if (StartClock < 45) StartUI::DrawSearch();
			if (StartClock < 40) StartUI::DrawHistory();
			if (StartClock < 35) StartUI::DrawMenu();
		}
	}
}