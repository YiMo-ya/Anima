#include "Shared.h"

//窗口定义
RenWin MainWindow;
//窗口大小
Vector2i WindowSize;

//屏幕大小
Vector2i ScreenSize;

//用户配置
UserData UD;

//是否可以使用DWM
bool CanUseDWM;

namespace AppPath
{
	namespace fs = std::filesystem;

	//当前程序路径
	fs::path ExePath = fs::current_path();

	//图片路径
	fs::path ImgPath = fs::current_path() / L"Image";
}

namespace UI
{
	//标准字体大小
	int FontSize;

	//标准色
	Color MainColor = Color(190,170,255);

	//标准填充色
	Color FillColor;

	//标准圆角半径
	int RoundSize;

	//基本偏移
	int BasicOffset;
}