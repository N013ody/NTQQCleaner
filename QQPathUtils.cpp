#include "QQPathUtils.h"
#include <windows.h>
#include <iostream>

#include "FileUtils.h"


bool IsValidUserFolder(const std::wstring& folderPath) {
 
    size_t lastBackslash = folderPath.find_last_of(L'\\');
    if (lastBackslash == std::wstring::npos) {
        return false;
    }

    std::wstring folderName = folderPath.substr(lastBackslash + 1);
    if (!FileUtils::IsAllDigitsFolder(folderName)) {
        return false;
    }


    std::wstring ntqqPath = folderPath + L"\\nt_qq";
    DWORD ntqqAttributes = GetFileAttributesW(ntqqPath.c_str());
    if (ntqqAttributes == INVALID_FILE_ATTRIBUTES ||
        !(ntqqAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
        return false;
    }

    return true;
}



std::wstring LocateUserDataInfoIni() {
    std::wstring pPublicDocsPath = L"";
    HRESULT hr = S_OK;
    std::wstring fullPath;

    hr = FileUtils::GetPublicDocumentsPath(pPublicDocsPath);

    if (SUCCEEDED(hr)) {
        if (!pPublicDocsPath.empty()) {
            
            return  pPublicDocsPath + L"\\Tencent\\QQ\\UserDataInfo.ini";
        }
    }
    else {
        std::wcerr << L"Failed to get PublicDocument path HRESULT: " << hr << std::endl;
        return L"";
    }

    return fullPath;
}

std::vector<std::wstring> FilterDigitalFolders(const std::wstring& searchPath) {
    std::vector<std::wstring> validFolders;


    std::wstring searchPattern = searchPath + L"\\*";

    WIN32_FIND_DATAW findData;
    HANDLE hFind = FindFirstFileW(searchPattern.c_str(), &findData);

    if (hFind == INVALID_HANDLE_VALUE) {
        std::wcerr << L"Can't open dir: " << searchPath << std::endl;
        return validFolders;
    }

    do {
     
        if (wcscmp(findData.cFileName, L".") == 0 ||
            wcscmp(findData.cFileName, L"..") == 0) {
            continue;
        }

  
        if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            std::wstring fullPath = searchPath + L"\\" + findData.cFileName;

            if (IsValidUserFolder(fullPath)) {
                validFolders.push_back(fullPath);
            }
        }

    } while (FindNextFileW(hFind, &findData) != 0);

    FindClose(hFind);
    return validFolders;
}
