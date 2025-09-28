#pragma once
#include <iostream>
#include <filesystem> 
#include <format>  
#include <winerror.h>

/// <summary>
/// 文件工具类
/// 获取目录 计算目录大小等
/// </summary>

namespace fs = std::filesystem;

enum class FileSizeType : uint8_t {
    Bytes = 0, 
    KB = 1,
    MB = 2,
    GB = 3
};

namespace FileUtils{

    /// <summary>
    /// 获取公共文档目录
    /// </summary>
    /// <param name="documentPath"></param>
    /// <returns></returns>
    HRESULT GetPublicDocumentsPath(std::wstring& documentPath);

    /// <summary>
    /// 
    /// </summary>
    /// <param name="dir_path">要计算大小的目录路径</param>
    /// <param name="type">返回大小的单位类型，默认为字节</param>
    /// <param name="follow_symlinks">是否跟随符号链接</param>
    /// <returns>回计算得到的目录大小</returns>
    double CalcDirectorySize(const fs::path& dir_path, FileSizeType type = FileSizeType::Bytes, bool follow_symlinks = false);

    /// <summary>
    /// 判断文件名是否为纯数字
    /// </summary>
    /// <param name="dir">要判断的路径</param>
    /// <returns></returns>
    bool IsAllDigitsFolder(const std::wstring& dir);

    /// <summary>
    /// 删除文件
    /// </summary>
    /// <param name="path"></param>
    /// <returns></returns>
    bool DeleteFile(const std::wstring& path);

    /// <summary>
    /// 删除目录
    /// </summary>
    /// <param name="path"></param>
    /// <returns></returns>
    bool DeleteDirectory(const std::wstring& path);

}
