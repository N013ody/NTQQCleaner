#include "FileUtils.h"
#include <shlobj.h>

namespace FileUtils {

    double CalcDirectorySize(const fs::path& dir_path, FileSizeType type, bool follow_symlinks) {
        uintmax_t total_size_in_bytes = 0;
        std::error_code ec;


        if (!fs::exists(dir_path, ec)) {
            std::cerr << std::format("Error: The path '{}' does not exist. ({})\n", dir_path.string(), ec.message());
            return 0;
        }
        if (!fs::is_directory(dir_path, ec)) {
            std::cerr << std::format("Error: '{}' is not a directory. ({})\n", dir_path.string(), ec.message());
            return 0;
        }

 
        auto iter_options = follow_symlinks ? fs::directory_options::follow_directory_symlink
            : fs::directory_options::none;

        try {

            fs::recursive_directory_iterator iter(dir_path, iter_options, ec);
            if (ec) {
                std::cerr << std::format("Failed to create directory iterator for '{}': {}\n", dir_path.string(), ec.message());
                return 0;
            }

    
            for (; iter != fs::recursive_directory_iterator(); iter.increment(ec)) {
                if (ec) {
                   
                    std::cerr << std::format("Warning: Could not access '{}': {}. Skipping.\n", iter->path().string(), ec.message());
                    ec.clear(); 
                }

                try {
                    const auto& entry = *iter;
                    if (entry.is_regular_file(ec) && !ec) {
                        total_size_in_bytes += entry.file_size(ec);
                        if (ec) {
                            std::cerr << std::format("Warning: Could not get file size for '{}': {}. Skipping.\n", entry.path().string(), ec.message());
                            ec.clear();
                        }
                    }
                }
                catch (const fs::filesystem_error& e) {
                    std::cerr << std::format("Warning: Exception while processing entry: {}. Skipping.\n", e.what());
                }
            }
        }
        catch (const fs::filesystem_error& e) {
            std::cerr << std::format("A filesystem error occurred during traversal: {}\n", e.what());
            return 0;
        }
        catch (const std::exception& e) {
            std::cerr << std::format("A standard exception occurred: {}\n", e.what());
            return 0;
        }


        double converted_size = static_cast<double>(total_size_in_bytes);
        switch (type) {
        case FileSizeType::KB:
            converted_size = total_size_in_bytes / 1024.0;
            break;
        case FileSizeType::MB:
            converted_size = total_size_in_bytes / (1024.0 * 1024.0);
            break;
        case FileSizeType::GB:
            converted_size = total_size_in_bytes / (1024.0 * 1024.0 * 1024.0);
            break;
        case FileSizeType::Bytes:
        default:
            break; 
        }

        return converted_size;
    }

    bool IsAllDigitsFolder(const std::wstring& str) {
        for (wchar_t c : str) {
            if (!isdigit(c)) {
                return false;
            }
        }
        return !str.empty();
    }

    HRESULT GetPublicDocumentsPath(std::wstring& documentPath) {
        wchar_t path[MAX_PATH];
        HRESULT hr = SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_COMMON_DOCUMENTS, NULL, 0, path));
        documentPath = path;
        return hr;
    }


    bool DeleteFile(const std::wstring& path) {
        std::error_code ec;


        if (!fs::exists(path, ec)) {
            return false;
        }


        if (!fs::remove(path, ec)) {
            return false;
        }

        return true;
    }


    bool DeleteDirectory(const std::wstring& path) {
        std::error_code ec;

        if (!fs::exists(path, ec)) {
            return false;
        }


        fs::remove_all(path, ec);

        return !ec;
    }

} 