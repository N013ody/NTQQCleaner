
#include "StringUtils.h"
#include <string>

#ifdef _WIN32
#include <windows.h>
#include <system_error>

std::string Wstring2String(const std::wstring& wstr) {
    if (wstr.empty()) return "";

    int size_needed = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(),
        NULL, 0, NULL, NULL);
    if (size_needed == 0) {
        DWORD error = GetLastError();
        throw std::system_error(error, std::system_category(), "WideCharToMultiByte failed");
    }

    std::string str(size_needed, 0);
    int result = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(),
        &str[0], size_needed, NULL, NULL);
    if (result == 0) {
        DWORD error = GetLastError();
        throw std::system_error(error, std::system_category(), "WideCharToMultiByte failed");
    }

    return str;
}

std::wstring String2Wstring(const std::string& str) {
    if (str.empty()) return L"";


    int size_needed = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), NULL, 0);
    if (size_needed == 0) {
        DWORD error = GetLastError();
        throw std::system_error(error, std::system_category(), "MultiByteToWideChar failed");
    }

    std::wstring wstr(size_needed, 0);
    int result = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(),
        &wstr[0], size_needed);
    if (result == 0) {
        DWORD error = GetLastError();
        throw std::system_error(error, std::system_category(), "MultiByteToWideChar failed");
    }

    return wstr;
}


#else
#include <locale>
#include <codecvt>


#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#elif defined(_MSC_VER)
#define _SILENCE_CXX17_CODECVT_HEADER_DEPRECATION_WARNING
#endif

std::string Wstring2String(const std::wstring& wstr) {
    std::wstring_convert<std::codecvt<wchar_t, char, std::mbstate_t>> converter;
    return converter.to_bytes(wstr);
}

std::wstring String2Wstring(const std::string& str) {
    std::wstring_convert<std::codecvt<wchar_t, char, std::mbstate_t>> converter;
    return converter.from_bytes(str);
}

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

#endif // _WIN32

