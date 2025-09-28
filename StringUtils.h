#pragma once
#include <string>
/// <summary>
/// 字符串相关函数
/// wstring sting 转换
/// </summary>
/// <param name="wstr"></param>
/// <returns></returns>
std::string Wstring2String(const std::wstring& wstr);
std::wstring String2Wstring(const std::string& str);