#include <limits>
#include "NTQQCleaner.h"
#include "QQPathUtils.h"
#include "IniHelper.h"
#include "FileUtils.h"
#include "StringUtils.h"
#include "CleanEngine.h"


std::wstring NTQQCleaner::userInfoPath = L"";
bool NTQQCleaner::running = true;
bool NTQQCleaner::isChinese = true;


std::map<std::string, std::pair<std::wstring, std::wstring>> localizedStrings = {
	{"main_menu", {L"请选择操作:\n1. 清理文件\n2. 列出文件夹\n3. 退出", L"Please choose an option:\n1. Clean files\n2. List folders\n3. Exit"}},
	{"clean_menu", {L"请选择清理模式:\n1. 清理日志\n2. 清理表情\n3. 清理图片\n4. 清理视频\n5. 全部清理\n6. 返回主菜单", L"Please choose cleaning mode:\n1. Clean logs\n2. Clean emojis\n3. Clean pictures\n4. Clean videos\n5. Clean all\n6. Back to main menu"}},
	{"list_menu", {L"请选择要列出的类型:\n1. 日志\n2. 表情\n3. 图片\n4. 视频\n5. 返回主菜单", L"Please choose type to list:\n1. Logs\n2. Emojis\n3. Pictures\n4. Videos\n5. Back to main menu"}},
	{"select_folder", {L"请选择要操作的文件夹 (输入数字):", L"Please select folder to operate (enter number):"}},
	{"no_folders", {L"未找到可用的用户文件夹", L"No available user folders found"}},
	{"cleaning", {L"正在清理...", L"Cleaning..."}},
	{"listing", {L"正在列出文件...", L"Listing files..."}},
	{"cleaned", {L"清理完成", L"Cleaning completed"}},
	{"total_size", {L"总大小: ", L"Total size: "}},
	{"gb_unit", {L" GB", L" GB"}},
	{"file_path", {L"文件路径: ", L"File path: "}},
	{"file_size", {L"文件大小: ", L"File size: "}},
	{"press_enter", {L"按回车键继续...", L"Press Enter to continue..."}},
	{"invalid_option", {L"无效选项", L"Invalid option"}},
	{"no_files", {L"未找到文件", L"No files found"}}
};


namespace Input {

	/// <summary>
	/// 让用户手动设置路径
	/// </summary>
	void SetPathByUser() {
		std::wstring wpath;

		if (NTQQCleaner::isChinese) {
			std::wcout << L"请输入userDataSavePath路径 (必需): ";
		}
		else {
			std::wcout << L"Please enter the path for userDataSavePath (required): ";
		}

		std::getline(std::wcin, wpath);
		IniHelper::userDataSavePath = Wstring2String(wpath);

		while (IniHelper::userDataSavePath.empty()) {
			if (NTQQCleaner::isChinese) {
				std::wcout << L"路径不能为空，请重新输入userDataSavePath路径: ";
			}
			else {
				std::wcout << L"This path cannot be empty. Please enter the path for userDataSavePath: ";
			}
			std::getline(std::wcin, wpath);
			IniHelper::userDataSavePath = Wstring2String(wpath);
		}

		if (NTQQCleaner::isChinese) {
			std::wcout << L"请输入oldVerDataPath路径 (可选，直接按回车跳过): ";
		}
		else {
			std::wcout << L"Please enter the path for oldVerDataPath (optional, press Enter to skip): ";
		}
		std::getline(std::wcin, wpath);
		IniHelper::oldVerDataPath = Wstring2String(wpath);
	}

	/// <summary>
	/// 选择语言
	/// </summary>
	void ChooseLanguage() {
		int choice;

		// 先显示提示信息
		if (NTQQCleaner::isChinese) {
			std::wcout << L"请选择语言 (1.中文 2.English): ";
		}
		else {
			std::wcout << L"Please choose language (1.中文 2.English): ";
		}

		// 确保输出缓冲区被刷新
		std::wcout.flush();

		// 直接读取输入，不要先调用ignore
		std::wcin >> choice;

		// 清除输入缓冲区中的剩余字符（包括换行符）
		std::wcin.ignore((std::numeric_limits<std::streamsize>::max)(), L'\n');

		NTQQCleaner::isChinese = (choice == 1);

		// 添加调试输出
		std::wcout << L"语言选择完成，当前语言: " << (NTQQCleaner::isChinese ? L"中文" : L"英文") << std::endl;
	}

}

namespace Output {
	// 显示文件夹选择菜单
	int ShowFolderSelectionMenu(const std::vector<std::wstring>& folders) {
		if (folders.empty()) {
			std::wcout << NTQQCleaner::GetLocalizedString("no_folders") << std::endl;
			return -1;
		}

		std::wcout << NTQQCleaner::GetLocalizedString("select_folder") << std::endl;
		for (size_t i = 0; i < folders.size(); i++) {
			std::wcout << i + 1 << L". " << folders[i] << std::endl;
		}

		int choice;
		// 修改为使用宽字符输入
		std::wcin >> choice;
		std::wcin.ignore();

		if (choice < 1 || choice > static_cast<int>(folders.size())) {
			std::wcout << NTQQCleaner::GetLocalizedString("invalid_option") << std::endl;
			return -1;
		}

		return choice - 1;
	}


	// 显示清理结果
	void ShowCleanResult(uintmax_t size, bool success) {
		double sizeGB = size / (1024.0 * 1024.0 * 1024.0);
		std::wcout << NTQQCleaner::GetLocalizedString("total_size")
			<< std::fixed << std::setprecision(2) << sizeGB
			<< NTQQCleaner::GetLocalizedString("gb_unit") << std::endl;

		if (success) {
			std::wcout << NTQQCleaner::GetLocalizedString("cleaned") << std::endl;
		}
	}

	// 显示文件列表
	void ShowFileList(const std::vector<Trash>& files, CleanEngine& engine) {
		if (files.empty()) {
			std::wcout << NTQQCleaner::GetLocalizedString("no_files") << std::endl;
			return;
		}

		double totalSize = 0;
		for (const auto& file : files) {
			double sizeGB = file.size / (1024.0 * 1024.0 * 1024.0);
			totalSize += sizeGB;

			std::wcout << NTQQCleaner::GetLocalizedString("file_path") << file.path << std::endl;
			std::wcout << NTQQCleaner::GetLocalizedString("file_size")
				<< std::fixed << std::setprecision(2) << sizeGB
				<< NTQQCleaner::GetLocalizedString("gb_unit") << std::endl;
			std::wcout << L"----------------------------------------" << std::endl;
		}

		std::wcout << NTQQCleaner::GetLocalizedString("total_size")
			<< std::fixed << std::setprecision(2) << totalSize
			<< NTQQCleaner::GetLocalizedString("gb_unit") << std::endl;
	}

}





/// <summary>
/// 程序初始化
/// </summary>
/// <returns></returns>
int NTQQCleaner::Init() {
	// 设置控制台编码为UTF-8
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

	// 设置控制台模式以支持中文输出
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	if (hOut != INVALID_HANDLE_VALUE) {
		DWORD dwMode = 0;
		if (GetConsoleMode(hOut, &dwMode)) {
			dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
			SetConsoleMode(hOut, dwMode);
		}
	}

	// 设置输入模式
	HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
	if (hIn != INVALID_HANDLE_VALUE) {
		SetConsoleMode(hIn, ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT | ENABLE_PROCESSED_INPUT);
	}

	// 设置本地化以支持中文
	std::locale::global(std::locale(""));
	std::wcout.imbue(std::locale(""));
	std::wcin.imbue(std::locale(""));

	userInfoPath = LocateUserDataInfoIni();
	Input::ChooseLanguage();

	std::wcerr << L"userInfoPath: " << userInfoPath << std::endl;

	if (IniHelper::ParseUserInfo(userInfoPath) != 0) {
		if (isChinese) {
			std::wcout << L"找到旧版QQ安装路径: " << String2Wstring(IniHelper::oldQQInstallPath) << std::endl;
			std::wcout << L"找到用户数据保存路径: " << String2Wstring(IniHelper::userDataSavePath) << std::endl;
			std::wcout << L"找到旧版用户数据路径: " << String2Wstring(IniHelper::oldVerDataPath) << std::endl;
		}
		else {
			std::wcout << L"Found old QQ installation path: " << String2Wstring(IniHelper::oldQQInstallPath) << std::endl;
			std::wcout << L"Found user data save path: " << String2Wstring(IniHelper::userDataSavePath) << std::endl;
			std::wcout << L"Found old version data path: " << String2Wstring(IniHelper::oldVerDataPath) << std::endl;
		}
	}
	else {
		if (isChinese) {
			std::wcout << L"无法解析UserDataInfo.ini" << std::endl;
			std::wcout << L"请手动输入路径" << std::endl;
		}
		else {
			std::wcout << L"Cannot parse UserDataInfo.ini" << std::endl;
			std::wcout << L"Please enter paths manually" << std::endl;
		}
		Input::SetPathByUser();
	}

	return 0;
}


int NTQQCleaner::Run() {
	std::vector<std::wstring> userFolders = FilterDigitalFolders(String2Wstring(IniHelper::userDataSavePath));
	std::vector<std::wstring> oldUserFolders = FilterDigitalFolders(String2Wstring(IniHelper::oldVerDataPath));

	std::vector<std::wstring> allFolders = userFolders;
	allFolders.insert(allFolders.end(), oldUserFolders.begin(), oldUserFolders.end());

	if (allFolders.empty()) {
		std::wcout << GetLocalizedString("no_folders") << std::endl;
		return -1;
	}

	while (running) {
		// 清除输入流状态
		std::wcin.clear();

		std::wcout << GetLocalizedString("main_menu") << std::endl;

		int choice;
		// 统一使用宽字符输入
		std::wcin >> choice;
		std::wcin.ignore((std::numeric_limits<std::streamsize>::max)(), L'\n');

		switch (choice) {
		case 1: {
			std::wcout << GetLocalizedString("clean_menu") << std::endl;
			int cleanChoice;
			// 统一使用宽字符输入
			std::wcin >> cleanChoice;
			std::wcin.ignore((std::numeric_limits<std::streamsize>::max)(), L'\n');

			if (cleanChoice < 1 || cleanChoice > 6) {
				std::wcout << GetLocalizedString("invalid_option") << std::endl;
				break;
			}

			if (cleanChoice == 6) break;

			int folderIndex = Output::ShowFolderSelectionMenu(allFolders);
			if (folderIndex == -1) break;

			CleanEngine engine(allFolders[folderIndex]);
			engine.ScanAllTrash();

			std::wcout << GetLocalizedString("cleaning") << std::endl;

			bool success = false;
			uintmax_t size = 0;

			switch (cleanChoice) {
			case 1:
				success = engine.DeleteTrashByType(TrashType::LOG);
				size = engine.GetTrashSizeByType<uintmax_t>(TrashType::LOG);
				break;
			case 2:
				success = engine.DeleteTrashByType(TrashType::EMOJI);
				size = engine.GetTrashSizeByType<uintmax_t>(TrashType::EMOJI);
				break;
			case 3:
				success = engine.DeleteTrashByType(TrashType::PIC);
				size = engine.GetTrashSizeByType<uintmax_t>(TrashType::PIC);
				break;
			case 4:
				success = engine.DeleteTrashByType(TrashType::VIEDO);
				size = engine.GetTrashSizeByType<uintmax_t>(TrashType::VIEDO);
				break;
			case 5:
				success = engine.DeleteAllTrash();
				size = engine.GetAllTrashSize();
				break;
			}

			Output::ShowCleanResult(size, success);
			std::wcout << GetLocalizedString("press_enter") << std::endl;
			// 统一使用宽字符输入
			std::wcin.get();
			break;
		}
		case 2: {
			std::wcout << GetLocalizedString("list_menu") << std::endl;
			int listChoice;
			// 统一使用宽字符输入
			std::wcin >> listChoice;
			std::wcin.ignore((std::numeric_limits<std::streamsize>::max)(), L'\n');

			if (listChoice < 1 || listChoice > 5) {
				std::wcout << GetLocalizedString("invalid_option") << std::endl;
				break;
			}

			if (listChoice == 5) break;

			int folderIndex = Output::ShowFolderSelectionMenu(allFolders);
			if (folderIndex == -1) break;

			CleanEngine engine(allFolders[folderIndex]);
			engine.ScanAllTrash();

			std::wcout << GetLocalizedString("listing") << std::endl;

			TrashType type;
			switch (listChoice) {
			case 1: type = TrashType::LOG; break;
			case 2: type = TrashType::EMOJI; break;
			case 3: type = TrashType::PIC; break;
			case 4: type = TrashType::VIEDO; break;
			}

			std::vector<Trash> files = engine.GetTrashByType(type);
			Output::ShowFileList(files, engine);

			std::wcout << GetLocalizedString("press_enter") << std::endl;
			// 统一使用宽字符输入
			std::wcin.get();
			break;
		}
		case 3:
			running = false;
			break;
		default:
			std::wcout << GetLocalizedString("invalid_option") << std::endl;
			break;
		}
	}

	return 0;
}


std::wstring NTQQCleaner::GetLocalizedString(const std::string& key) {
	auto it = localizedStrings.find(key);
	if (it != localizedStrings.end()) {
		return isChinese ? it->second.first : it->second.second;
	}
	return L"";
}

