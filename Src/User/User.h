#pragma once
#include "Xs/Xs.h"

class UserData
{
public:
	//是否为深色模式
	bool IsDarkMode = true;



	//日志级别
	int DebugLogLevel = 0;

	//加载用户数据
	void LoadUserData(std::wstring filename);

	//初始化用户数据
	void InitUserData(std::wstring filename);
};