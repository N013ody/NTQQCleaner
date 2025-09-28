#pragma once
#include <string>

namespace NTQQCleaner {

	extern bool running;
	extern bool isChinese;
	extern std::wstring userInfoPath;

	/// <summary>
	/// 程序初始化
	/// </summary>
	/// <returns></returns>
	int Init();

	/// <summary>
	/// 程序主运行
	/// </summary>
	/// <returns></returns>
	int Run();

	/// <summary>
	/// 程序UI绘制
	/// </summary>
	/// <returns></returns>
	int Draw();


	/// <summary>
	/// 本地化字符串
	/// </summary>
	/// <param name="key"></param>
	/// <returns></returns>
	std::wstring GetLocalizedString(const std::string& key);
}