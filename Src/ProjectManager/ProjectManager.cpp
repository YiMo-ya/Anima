#include "ProjectManager.h"

namespace ProjectManager
{
	//创建项目
	void CreateProject(std::filesystem::path path,AnimaProject& project)
	{
		using namespace std;

		filesystem::create_directory(path / project.ProjectName);
		
		filesystem::create_directory(path / project.ProjectName / L".resoures");
		filesystem::create_directory(path / project.ProjectName / L".as");
		filesystem::create_directory(path / project.ProjectName / L".project");

		ofstream Out((path / project.ProjectName / project.ProjectName).wstring() + L".ana");
		Out << project.ProjectName;
		Out.close();
	}
}