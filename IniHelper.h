#pragma once
#include <windows.h>
#include <shlobj.h>
#include <string>
#include <iostream>
#include <unordered_map>
#include "lib/simpleini/SimpleIni.h"

#define USER_DATA "UserDataSet"
#define USER_IMPORT "UserDataImportSet"

namespace IniHelper{

	extern std::string oldQQInstallPath;
	extern std::string userDataSavePath;
	extern std::string oldVerDataPath;

	/// <summary>
	/// 解析QQ配置文件
	/// </summary>
	/// <param name="path"></param>
	/// <returns>返回0失败 1成功 </returns>
	int ParseUserInfo(std::wstring path);

}