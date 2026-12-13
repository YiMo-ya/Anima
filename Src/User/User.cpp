#include "User.h"

#include "Xs/Xs.h"

#include "Shared.h"
#include "Debug/Debug.h"

//辅助函数
namespace
{
	//解析配置
	std::vector<std::wstring> GetConfig(std::wstring config)
	{
        std::vector<std::wstring> out;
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

        return out;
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

        //读取配置
        while (getline(UserDataIn,ConfigTemp))
        {
            //解析配置
            vector<wstring> Config = GetConfig(XString::Convert::utf8_to_wstring(ConfigTemp));

            //解析不为空
            if (Config.size() > 1)
            {
                if (Config[0] == L"DarkMode")
                {
                    UD.IsDarkMode = Config[1] == L"true" ? true : false;
                }
            }

        }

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
    
    filesystem::create_directory(L"User");

	ofstream UserDataOut(AppPath::ExePath / L"User" / filename);

    if(UserDataOut.is_open())
    {
        UserDataOut << "DarkMode:true" << endl;
    }

	UserDataOut.close();
}