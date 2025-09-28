#pragma once
#include <vector>
#include <string>
#include "FileUtils.h"
#include <map>
#include <algorithm>
#include <filesystem>

namespace fs = std::filesystem;

enum class TrashType : uint8_t {
    EMOJI = 0,
    LOG = 1,
    PIC = 2,
    VIEDO = 3,
};

struct Trash {
    TrashType type;
    std::wstring path;
    uint64_t size;
};

class CleanEngine {
public:
    CleanEngine(const std::wstring path) {
        if (!path.empty())
            basePath = path;

        trashPaths = {
            {TrashType::EMOJI, basePath + L"\\nt_qq\\nt_data\\Emoji\\emoji-recv"},
            {TrashType::LOG, basePath + L"\\nt_qq\\nt_data\\log"},
            {TrashType::PIC, basePath + L"\\nt_qq\\nt_data\\Pic"},
            {TrashType::VIEDO, basePath + L"\\nt_qq\\nt_data\\Video"}
        };
    }

    bool ScanAllTrash() {
        scannedTrash.clear();

        for (const auto& [type, path] : trashPaths) {
            ScanTrashByType(type);
        }

        return !scannedTrash.empty();
    }

    bool ScanTrashByType(TrashType type) {
        auto it = trashPaths.find(type);
        if (it == trashPaths.end()) {
            return false;
        }

        const std::wstring& path = it->second;

        // 移除已扫描的该类型垃圾
        scannedTrash.erase(
            std::remove_if(scannedTrash.begin(), scannedTrash.end(),
                [type](const Trash& trash) { return trash.type == type; }),
            scannedTrash.end()
        );

        std::error_code ec;
        if (!fs::exists(path, ec)) {
            return false;
        }

        try {
            if (fs::is_directory(path, ec)) {
                if (type == TrashType::LOG) {
                    // 对于日志文件，扫描单个文件
                    for (const auto& entry : fs::directory_iterator(path, ec)) {
                        if (fs::is_regular_file(entry, ec)) {
                            Trash trash;
                            trash.type = type;
                            trash.path = entry.path().wstring();
                            trash.size = fs::file_size(entry, ec);

                            if (!ec) {
                                scannedTrash.push_back(trash);
                            }
                        }
                    }
                }
                else {
                    // 对于其他类型，扫描整个目录
                    double size = FileUtils::CalcDirectorySize(path, FileSizeType::Bytes, false);

                    Trash trash;
                    trash.type = type;
                    trash.path = path;
                    trash.size = static_cast<uint64_t>(size);

                    scannedTrash.push_back(trash);
                }
                return true;
            }
        }
        catch (const fs::filesystem_error& e) {
            return false;
        }

        return false;
    }

    uintmax_t GetAllTrashSize() {
        uintmax_t totalSize = 0;

        for (const auto& trash : scannedTrash) {
            totalSize += trash.size;
        }

        return totalSize;
    }

    template<typename T>
    T GetTrashSizeByType(TrashType type) {
        uintmax_t totalSize = 0;

        for (const auto& trash : scannedTrash) {
            if (trash.type == type) {
                totalSize += trash.size;
            }
        }

        if constexpr (std::is_same_v<T, uintmax_t>) {
            return totalSize;
        }
        else if constexpr (std::is_same_v<T, double>) {
            return totalSize / (1024.0 * 1024.0);
        }
        else {
            return static_cast<T>(0);
        }
    }

    template<>
    double GetTrashSizeByType<double>(TrashType type) {
        uintmax_t totalSize = 0;

        for (const auto& trash : scannedTrash) {
            if (trash.type == type) {
                totalSize += trash.size;
            }
        }

        return totalSize / (1024.0 * 1024.0);
    }

    bool DeleteAllTrash() {
        bool allSuccess = true;

        for (const auto& [type, path] : trashPaths) {
            if (!DeleteTrashByType(type)) {
                allSuccess = false;
            }
        }

        return allSuccess;
    }

    bool DeleteTrashByType(TrashType type) {
        auto it = trashPaths.find(type);
        if (it == trashPaths.end()) {
            return false;
        }

        const std::wstring& path = it->second;

        std::error_code ec;
        if (!fs::exists(path, ec)) {
            return false;
        }

        try {
            if (fs::is_directory(path, ec)) {
                if (type == TrashType::LOG) {
                    // 对于日志文件，删除目录中的所有文件但保留目录
                    for (const auto& entry : fs::directory_iterator(path, ec)) {
                        if (fs::is_regular_file(entry, ec)) {
                            if (!fs::remove(entry.path(), ec)) {
                                return false;
                            }
                        }
                    }
                }
                else {
                    // 对于其他类型，直接删除整个目录及其内容，然后重新创建空目录
                    fs::remove_all(path, ec);
                    fs::create_directories(path, ec);
                }
                return !ec;
            }
        }
        catch (const fs::filesystem_error& e) {
            return false;
        }

        return false;
    }

    const std::vector<Trash>& GetScannedTrash() const {
        return scannedTrash;
    }

    void ClearScannedTrash() {
        scannedTrash.clear();
    }

    std::vector<Trash> GetTrashByType(TrashType type) {
        std::vector<Trash> result;
        for (const auto& trash : scannedTrash) {
            if (trash.type == type) {
                result.push_back(trash);
            }
        }
        return result;
    }

    std::wstring GetTypeName(TrashType type, bool inChinese) {
        switch (type) {
        case TrashType::EMOJI: return inChinese ? L"表情" : L"Emoji";
        case TrashType::LOG: return inChinese ? L"日志" : L"Log";
        case TrashType::PIC: return inChinese ? L"图片" : L"Picture";
        case TrashType::VIEDO: return inChinese ? L"视频" : L"Video";
        default: return L"";
        }
    }

private:
    std::wstring basePath;
    std::map<TrashType, std::wstring> trashPaths;
    std::vector<Trash> scannedTrash;
};