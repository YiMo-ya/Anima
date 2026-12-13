#pragma once
#include "Xs/Xs.h"
#include "User/User.h"

//主窗口
extern RenWin MainWindow;
//窗口大小
extern Vector2i WindowSize;

//屏幕大小
extern Vector2i ScreenSize;

//用户配置
extern UserData UD;

//是否可以使用DWM
extern bool CanUseDWM;

namespace AppPath
{
	namespace fs = std::filesystem;

	extern fs::path ExePath,ImgPath;
}

namespace UI
{
	//标准字体大小
	extern int FontSize;

	template<typename... Args>
	static bool IsAnimations(Args&&... args) {
		return (... || args.IsAnimation());
	}

	//标准色
	extern Color MainColor;

	//标准填充色
	extern Color FillColor;

	//标准圆角半径
	extern int RoundSize;

	//基本偏移
	extern int BasicOffset;
}