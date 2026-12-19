#pragma once

#include "Xs/Xs.h"

class AnimaProject
{
public:
	//项目名称
	std::string ProjectName = "MyProject";
	//项目路径
	std::filesystem::path ProjectPath = xs::XFile::GetDir::Desktop();
	//项目大小
	int w = 1920, h = 1080;
	//项目帧率
	int fps = 30;
};

namespace ProjectManager
{
	//创建项目
	void CreateProject(std::filesystem::path path,AnimaProject& project);
}