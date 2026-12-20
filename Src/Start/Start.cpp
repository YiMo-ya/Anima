#include "Start.h"
#include "UI/UI.h"
#include "Shared.h"
#include "NewProject/NewProject.h"

namespace Start
{
	static std::wstring Title = L"开始";
	int StartClock = 50;

	//搜索字符
	std::string SearchText;

	//是否进入新建项目
	static bool NeedEnterNewProject = false;

	namespace History
	{
		struct His
		{
			std::wstring ProjectName;
			std::filesystem::path ProjectPath;
			std::wstring LastOpenTime;

			xs::EV2 pos;
		};
		std::vector<His> Historys;

		//初始化历史
		void InitHistory()
		{
			Historys.clear();

			using namespace std;
			using namespace xs;

			//读取历史记录
			filesystem::path FilePath = AppPath::ExePath / L"User" / L"HisData.dat";

			ifstream HisIn(FilePath);
			if (HisIn.is_open())
			{
				string ProjectName, ProjectPath, LastOpenTime;

				while(!HisIn.eof())
				{
					HisIn >> ProjectName >> ProjectPath >> LastOpenTime;

					if (!ProjectName.empty() && !ProjectPath.empty() && !LastOpenTime.empty())
					{
						Historys.push_back({ 
							XString::Convert::utf8_to_wstring(ProjectName) ,
							filesystem::path(ProjectPath),
							XString::Convert::utf8_to_wstring(LastOpenTime) });
					}
				}
			}
			HisIn.close();

		}

		//创建历史
		void CreateHistory(std::wstring ProjectName,std::wstring ProjectPath)
		{
			using namespace std;
			using namespace xs;

			wstring TimeString = to_wstring(XTime::GetTimeNow_Month()) + L"." + to_wstring(XTime::GetTimeNow_Day());
			Historys.insert(Historys.begin(), { ProjectName,std::filesystem::path(ProjectPath),TimeString });
		}

		//置顶历史
		void FlushHistory(int index)
		{
			// 越界保护：空列表或下标非法直接返回，避免对无效迭代器做旋转
			if (index <= 0 || index >= static_cast<int>(Historys.size())) return;

			// 只把第 index 项提到队首，前面的 0..index-1 整体后移一位
			// 用 rotate 实现：[0,index) 与 [index,index+1) 交换，等价于「单元素上移」
			His Target = std::move(Historys[index]);
			Historys.erase(Historys.begin() + index);
			Historys.insert(Historys.begin(), std::move(Target));
		}
	}

	namespace StartUI
	{
		using namespace xs;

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
				pos.y.SetAnimation(WindowSize.y / 15, 15);

				if(NeedResizeAnimation)
				{
					LineX.SetAnimationStartValue(WindowSize.x / 7);
					LineX.SetAnimation(WindowSize.x / 8,15);
					LineX2.SetAnimation(WindowSize.x * 0.95, 15);
				}
				else
				{
					LineX.SetAnimationStartValue(WindowSize.x / 8);
					LineX2.SetAnimationStartValue(WindowSize.x / 8);
					LineX2.SetAnimation(WindowSize.x * 0.95, 15);
				}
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

		void DrawSearch()
		{
			using namespace std;
			using namespace xs;

			RenWin& window = MainWindow;

			static RenderTexture SearchRt;

			static UI::InPutRectUI Input;
			static IMAGE Icon;

			static bool NeedRedraw = true;

			//动画
			static EV2 size, pos;
			static EV alpha;

			//边框alpha
			static int BorderAlpha = 0;

			//初始化
			static bool init = false;
			if (!init || (NeedResizeAnimation && StartClock == 44))
			{
				//设置大小动画
				size.x.SetAnimationStartValue(WindowSize.x / 1.5);
				size.y.SetAnimationStartValue(WindowSize.y / 25);

				//设置位置动画
				pos.x.SetAnimationStartValue(WindowSize.x / 50);
				pos.y.SetAnimationStartValue(WindowSize.y / 7 + UI::BasicOffset);
				pos.y.SetAnimation(WindowSize.y / 7,15);

				Input.CurSpeed = 1;
				Input.CurColor = Input.TextColor = UD.IsDarkMode ? Color::White : Color::Black;

				Input.tips = "键入以筛选历史";
				Input.TipColor = Color(150, 150, 150);

				//设置透明度动画
				alpha.SetAnimationStartValue(0);
				alpha.SetAnimation(255, 15);

				if(!init)
				{
					//获取图像
					XImage::NewImage(Icon, AppPath::ImgPath / L"Start" / L"Search.dll");
				}

				init = true;
				NeedRedraw = true;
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

			//设置输入框
			Input.x = WindowSize.x / 50, Input.y = pos.y.value;
			Input.w = size.x.value, Input.h = WindowSize.y / 25;
			Input.fx = Input.x + UI::BasicOffset / 2;
			Input.fy = Input.y + Input.h / 2;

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

			//绘制输入
			XText::SetFontSize(UI::FontSize);
			Input.Draw(window, SearchText);

			//绘制搜索框
			float Scale = size.y.value / 1.3 / 512.0;
			if (!Input.IsCin) Icon.color = Color(150, 150, 150);
			else Icon.color = UD.IsDarkMode ? Color::White : Color::Black;
			XImage::PutScaleImage(Icon, pos.x.value + size.x.value * 0.98, pos.y.value + size.y.value / 2, Scale, Scale, window, 1, 0.5);

			//消息处理
			if (XMsg::MouseMsg::IsMouseIn(pos.x.value, pos.y.value, size.x.value, size.y.value))
			{
				if (BorderAlpha + 40 < 255) BorderAlpha += 40;
				else BorderAlpha = 255;
			}
			else
			{
				if(Input.IsCin)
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
			if (!init || (NeedResizeAnimation && StartClock == 39))
			{
				init = true;

				NeedRedraw = true;

				//设置位置动画
				pos.x.SetAnimationStartValue(WindowSize.x / 50);
				pos.y.SetAnimationStartValue(WindowSize.y / 5 + UI::BasicOffset);
				pos.y.SetAnimation(WindowSize.y / 5, 15);

				//设置大小动画
				size.x.SetAnimationStartValue(WindowSize.x / 1.5);
				size.y.SetAnimationStartValue(WindowSize.y * 0.7);

				//设置透明度
				alpha.SetAnimationStartValue(0);
				alpha.SetAnimation(255, 15);
			}

			//窗口变化时重设位置与大小
			if (XMsg::WindowMsg::IsWindowResize())
			{
				//设置位置动画
				pos.x.SetAnimation(WindowSize.x / 50, 15);
				pos.y.SetAnimation(WindowSize.y / 5, 15);

				//设置大小动画
				size.x.SetAnimation(WindowSize.x / 1.5, 15);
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
			int WheelMin = -(int)(History::Historys.size() - 5) * ProjectChooseSizeH;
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
				if(ScrollClock == 0)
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
				ScrollLineW.SetAnimation(max(1, ScreenSize.x / 1000),15);
			}
			

			//搜索
			static std::string SearchTextTemp;
			if (SearchTextTemp != SearchText)
			{
				SearchTextTemp = SearchText;
				NeedRedraw = true;
			}

			static int ChooseIndex = -1;
			static int MoreIndex = -1;
			//重绘
			if (NeedRedraw)
			{
				int NewW = size.x.value + 2, NewH = size.y.value + 2;
				if (HistoryRt.resize({ unsigned int(NewW),unsigned int(NewH) }))
				{
					NeedRedraw = false;
					bool NeedReDrawAgain = false;

					static Color ClearColor = UD.IsDarkMode ? Color(0, 0, 0, 0) : Color(255, 255, 255, 0);
					HistoryRt.clear(ClearColor);

					//绘制底色
					XGraph::SetFillColor(UI::FillColor);
					XGraph::RectangleShape::FillRoundRect_WithoutBorder(1, 1, size.x.value, size.y.value, UI::RoundSize, HistoryRt);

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
					XGraph::LineShape::Line(size.x.value * 0.99,y1 ,
						size.x.value * 0.99,y2 , HistoryRt);
				

					//绘制历史

					static IMAGE ProjectIcon;
					//初始化图标
					static bool Init = false;
					if (!Init)
					{
						XImage::NewImage(ProjectIcon, AppPath::ImgPath / L"Start" / L"Project.dll");

						Init = true;
					}

					//初始化垃圾桶
					static IMAGE DelIcon;
					static bool DelIconInit = false;
					if (!DelIconInit)
					{
						DelIconInit = true;

						XImage::NewImage(DelIcon, AppPath::ImgPath / L"Start" / L"Del.dll");
					}

					for (int i = 0; i < History::Historys.size();i++)
					{
						auto& it = History::Historys[i];

						int w = size.x.value;
						static int h = ProjectChooseSizeH;

						//计算坐标
						int x = it.pos.x.value,y = it.pos.y.value + Wheel + i * h;

						it.pos.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
						it.pos.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);

						if (it.pos.x.IsAnimation() || it.pos.y.IsAnimation()) NeedReDrawAgain = true;

						//搜索排除
						bool IsSearch = true;
						if (!SearchText.empty())
						{
							if (!XString::Find::contains(XString::Convert::wstring_to_utf8(it.ProjectName), SearchText)
								&& !XString::Find::contains(XString::Convert::wstring_to_utf8(it.ProjectPath), SearchText)
								&& !XString::Find::contains(XString::Convert::wstring_to_utf8(it.LastOpenTime), SearchText))
							{
								IsSearch = false;
							}
						}

						//排除绘制
						if (y + h < 0) continue;
						if (y > size.y.value) break;

						if (IsSearch)
						{
							if (XMsg::MouseMsg::IsMouseIn(pos.x.value + x, pos.y.value + y, w * 0.98, h))
							{
								static Color FillColor = UD.IsDarkMode ? Color(70, 70, 70, 170) : Color(200, 200, 200, 170);
								XGraph::SetFillColor(FillColor);
								XGraph::RectangleShape::FillRoundRect_WithoutBorder(x + w / 50, y + h / 50, w * 0.96, h * 0.96, UI::RoundSize, HistoryRt);

								ChooseIndex = i;
							}
							else if(ChooseIndex == i) ChooseIndex = -1;
						}
						else if (ChooseIndex == i) ChooseIndex = -1;

						//绘制
						
						//垃圾桶
						if (it.pos.x.value < 0)
						{
							if(it.pos.x.IsAnimation())
							{
								if(it.pos.x.end != 0)
								{
									XGraph::SetFillColor(Color(255, 100, 100, 255 * it.pos.x.frame / it.pos.x.totalframe));
									DelIcon.color.a = 255 * it.pos.x.frame / it.pos.x.totalframe;
								}
								else
								{
									DelIcon.color.a = 255 - 255 * it.pos.x.frame / it.pos.x.totalframe;;
									XGraph::SetFillColor(Color(255, 100, 100, 255 - 255 * it.pos.x.frame / it.pos.x.totalframe));
								}
							}
							else
							{
								XGraph::SetFillColor(Color(255, 100, 100, 255));
								DelIcon.color.a = 255;
							}
							XGraph::RectangleShape::FillRoundRect_WithoutBorder(
								x + w * 0.96, y, -x, h, UI::RoundSize, HistoryRt);
							static float Scale = ScreenSize.x / 45 / 512.0;
							if (it.pos.x.end != 0)
								XImage::PutScaleImage(DelIcon, w * 0.96 + x / 2, y + h / 2, Scale, Scale, HistoryRt, 0.5, 0.5);
						}

						//图标
						static float Scale = WindowSize.x / 25 / 512.0;
						if (!IsSearch) ProjectIcon.color.a = 100;
						else ProjectIcon.color.a = 255;
						XImage::PutScaleImage(ProjectIcon, x + w / 15, y + h / 2, Scale, Scale, HistoryRt, 0.5, 0.5);

						//项目名称
						static int FontSize = UI::FontSize;
						static Color FontColor = UD.IsDarkMode ? Color::White : Color::Black;
						if (IsSearch) FontColor.a = 255;
						else FontColor.a = 100;
						XText::SetFontConfig(FontColor, FontSize);
						XText::SetFontAdjust(ADJUST_LEFT, ADJUST_CENTER);
						XText::Xyprintf(x + w / 8 ,y + h / 2.3, it.ProjectName, HistoryRt);

						//项目路径
						if(IsSearch) XText::SetFontConfig(Color(150,150,150), FontSize * 0.9);
						else XText::SetFontConfig(Color(150, 150, 150,100), FontSize * 0.9);
						XText::SetFontAdjust(ADJUST_LEFT, ADJUST_BOTTOM);
						XText::Xyprintf(x + w / 8, y + h / 1.3, it.ProjectPath, HistoryRt);

						//上次打开时间
						XText::SetFontConfig(FontColor, FontSize * 0.9);
						XText::SetFontAdjust(ADJUST_RIGHT, ADJUST_CENTER);
						XText::Xyprintf(x + w * 0.9, y + h / 2, it.LastOpenTime, HistoryRt);
					}

					HistoryRt.display();

					if (NeedReDrawAgain) NeedRedraw = true;
				}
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

				if (XMsg::MouseMsg::IsMouseMove())
				{
					NeedRedraw = true;
				}
				//右键处理
				if (XMsg::MouseMsg::IsMouseDown(VK::MouseRight) && ChooseIndex > -1)
				{
					int OffsetX = -ScreenSize.x / 25;
					History::Historys[ChooseIndex].pos.x.SetAnimation(OffsetX, 15);

					if (MoreIndex > -1)
					{
						History::Historys[MoreIndex].pos.x.SetAnimation(0, 15);
					}

					if(MoreIndex != ChooseIndex)
					{
						MoreIndex = ChooseIndex;
					}
					else MoreIndex = -1;

					NeedRedraw = true;
				}
				//左键处理
				if (XMsg::MouseMsg::IsMouseDown(VK::MouseLeft) && ChooseIndex > -1)
				{
					if (MoreIndex != ChooseIndex)
					{
						//加载历史项目
					}
					else
					{
						History::Historys[MoreIndex].pos.x.SetAnimation(0, 15);
						MoreIndex = -1;
						NeedRedraw = true;
					}
				}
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
			if (!init || (NeedResizeAnimation && StartClock == 34))
			{
				filesystem::path ImagePath = AppPath::ImgPath / L"Start";
				wstring FileName[3] = { L"New.dll",L"Open.dll",L"Set.dll" };

				for (int i = 0; i < 3; i++)
				{
					if(!init)
					{
						//加载图像
						XImage::NewImage(Icon[i], ImagePath / FileName[i]);
					}

					//设置位置动画
					pos[i].x.SetAnimationStartValue(UI::BasicOffset * 4);
					pos[i].y.SetAnimationStartValue(UI::BasicOffset * 2 + UI::BasicOffset * 2 * i);
					pos[i].y.SetAnimation(UI::BasicOffset + UI::BasicOffset * 2 * i, 15);

					//设置透明度
					alpha[i].SetAnimationStartValue(0);
					alpha[i].SetAnimation(255, 15);

					BackAlpha[i] = 0;
				}

				totalpos.x.SetAnimationStartValue(WindowSize.x * 0.7);
				totalpos.y.SetAnimationStartValue(WindowSize.y / 5);

				size.x.SetAnimationStartValue(WindowSize.x * 0.2);
				size.y.SetAnimationStartValue(WindowSize.y / 2);

				init = true;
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

						XImage::PutScaleImage(Icon[i], 1 + UI::BasicOffset * 3, 1 + pos[i].y.value, Scale, Scale, MenuRt,0.5,0.5);
					}

					MenuRt.display();
				}
			}

			//背景绘制
			for (int i = 0; i < 3; i++)
			{
				static int H = UI::BasicOffset * 1.8;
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
				static int H = UI::BasicOffset * 1.8;
				if (XMsg::MouseMsg::IsMouseIn(
					totalpos.x.value, totalpos.y.value + pos[i].y.value - H / 2,
					size.x.value, H))
				{
					if (BackAlpha[i] + 40 < 100) BackAlpha[i] += 40;
					else BackAlpha[i] = 100;

					if (XMsg::MouseMsg::IsMouseDown(VK::MouseLeft))
					{
						//新建项目
						if (i == 0)
						{
							NeedEnterNewProject = true;
						}
						//打开项目
						if (i == 1)
						{
							XFile::Pick::PickFiles(
								"选择项目文件",
								{ { "Anima Project File","*.ana" } },
								XFile::GetDir::Desktop().string(), false, window.getNativeHandle());
						}
						//设置
						if (i == 2)
						{

						}
					}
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

		XWindow::SetTitle(window, "Anima Studio - 开始");

		//初始化历史记录
		History::InitHistory();
		
		StartClock = 50;

		while (XMsg::IsOpen(window))
		{
			XWindow::DelayFps(window, 30);
			WindowSize = XWindow::GetWindowSize(window);

			//绘制背景
			static Color BackColor = UD.IsDarkMode ? Color(30, 30, 30, 100) : Color(255, 255, 255, 30);
			XGraph::SetFillColor(BackColor);
			XGraph::RectangleShape::FillRect_WithoutBorder(0, 0, WindowSize.x, WindowSize.y, window);

			//新建项目
			if (NeedEnterNewProject)
			{
				NewProject::Enter();
				NeedEnterNewProject = false;

				//重设动画
				StartUI::NeedResizeAnimation = true;
				StartClock = 50;

				//重设窗口标题
				XWindow::SetTitle(window, "Anima Studio - 开始");

				WindowSize = XWindow::GetWindowSize(window);
			}

			if (StartClock > 0) StartClock -= 1;
			if(StartClock < 50) StartUI::DrawTitle();
			if (StartClock < 45) StartUI::DrawSearch();
			if (StartClock < 40) StartUI::DrawHistory();
			if (StartClock < 35) StartUI::DrawMenu();

			if(StartClock == 0) StartUI::NeedResizeAnimation = false;
		}
	}
}