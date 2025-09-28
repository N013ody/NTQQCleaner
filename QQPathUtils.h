#pragma once
#include <string>
#include <windows.h>
#include "winerror.h"
#include <vector>



/// <summary>
/// 获取QQ用户数据文件夹路径
/// </summary>
/// <returns></returns>
std::wstring LocateUserDataInfoIni();

/// <summary>
/// 过滤并获取所有用户文件夹路径
/// </summary>
/// <param name="searchPath"></param>
/// <returns></returns>
std::vector<std::wstring> FilterDigitalFolders(const std::wstring& searchPath);

/// <summary>
/// 判断是否是用户数据文件夹
/// </summary>
/// <param name="folderPath">要判断的文件夹路径</param>
/// <returns></returns>
bool IsValidUserFolder(const std::wstring& folderPath);

