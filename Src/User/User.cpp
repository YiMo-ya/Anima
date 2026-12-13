#include "User.h"

#include "Xs/Xs.h"

#include "Shared.h"
#include "Debug/Debug.h"

//辅助函数
namespace
{
	//解析配置
	/// <summary>
	/// 按分隔符（: , { }）拆分配置字符串
	/// </summary>
	/// <param name="config">待解析的配置字符串，只读引用避免整串拷贝</param>
	/// <param name="out">解析结果输出容器，函数内部会先清空</param>
	void GetConfig(const std::wstring& config, std::vector<std::wstring>& out)
	{
        out.clear();
        std::wstring cur;

        for (wchar_t c : config) {
            if (c == L':' || c == L',' || c == '{' || c == '}') {
                if (!cur.empty()) {
                    out.push_back(cur);
                    cur.clear();
                }
            }
            else {
                cur += c;
            }
        }
        if (!cur.empty())
            out.push_back(cur);
	}
}

//加载用户数据
void UserData::LoadUserData(std::wstring filename)
{
    using namespace std;
    using namespace xs;

    ifstream UserDataIn(AppPath::ExePath / L"User" / filename);

    if (UserDataIn.is_open())
    {
        //配置（未解析）
        string ConfigTemp;

        //解析结果容器，循环外复用，避免每行重新分配
        vector<wstring> Config;

        //读取配置
        while (getline(UserDataIn,ConfigTemp))
        {
            //解析配置
            GetConfig(XString::Convert::utf8_to_wstring(ConfigTemp), Config);

            //解析不为空
            if (Config.size() > 1)
            {
                if (Config[0] == L"DarkMode")
                {
                    UD.IsDarkMode = Config[1] == L"true" ? true : false;
                }
            }

        }

        //显式关闭，与项目其他 ifstream 用法保持一致
        UserDataIn.close();
    }
    else
    {
        Debug::Push(L"Failed to load user data.Load path:User/" + filename, 2);

        InitUserData(filename);
    }
}

//初始化用户数据
void UserData::InitUserData(std::wstring filename)
{
	using namespace std;
    using namespace xs;
    
    //统一使用 ExePath 拼接的绝对路径（与 LoadUserData 的读取路径保持一致），
    //并用 error_code 重载避免目录已存在或权限问题时抛异常
    std::error_code ec;
    filesystem::create_directories(AppPath::ExePath / L"User", ec);

	ofstream UserDataOut(AppPath::ExePath / L"User" / filename);

    if(UserDataOut.is_open())
    {
        UserDataOut << "DarkMode:true" << endl;
    }

	UserDataOut.close();
}