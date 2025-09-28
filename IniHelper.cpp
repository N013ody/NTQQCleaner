#include "IniHelper.h"
#include <iostream>

std::string IniHelper::oldQQInstallPath = "";
std::string IniHelper::userDataSavePath = "";
std::string IniHelper::oldVerDataPath = "";

int IniHelper::ParseUserInfo(std::wstring path)
{
	CSimpleIniA userInfo;
	userInfo.SetUnicode(true);

    SI_Error rc = userInfo.LoadFile(path.c_str());
    if (rc < 0) {
        std::cerr << "Failed to load INI file. Error code: " << rc << std::endl;
        return 0;
    }

    userDataSavePath = userInfo.GetValue(USER_DATA, "UserDataSavePath", "");
    oldVerDataPath = userInfo.GetValue(USER_IMPORT, "OldVerDataPath", "");
    oldQQInstallPath = userInfo.GetValue(USER_IMPORT, "OldQQInstallPath", "");

    return 1;
}
