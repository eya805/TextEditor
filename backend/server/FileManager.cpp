#include "FileManager.h"
#include "validation/Validation.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif
namespace fs = std::filesystem;
namespace {
fs::path directory() {
    fs::path dir = "backend/documents";
    if (fs::is_symlink("backend") || fs::is_symlink(dir))
        throw std::runtime_error("unsafe folder");
    fs::create_directories(dir);
    return dir;
}
fs::path pathFor(const std::string &name) {
    auto p = directory() / name;
    if (!Validation::filename(name) || fs::is_symlink(p) ||
        (fs::exists(p) && !fs::is_regular_file(p)))
        throw ApiError{400, "INVALID_FILENAME", "Invalid file"};
    return p;
}
} // namespace
std::vector<std::string> FileManager::list() {
    std::vector<std::string> result;
    for (auto &item : fs::directory_iterator(directory())) {
        auto name = item.path().filename().u8string();
        if (Validation::filename(name) && !item.is_symlink() && item.is_regular_file())
            result.push_back(name);
    }
    std::sort(result.begin(), result.end());
    return result;
}
std::string FileManager::open(const std::string &name) {
    auto p = pathFor(name);
    if (!fs::exists(p))
        throw ApiError{404, "FILE_NOT_FOUND", "File not found"};
    if (fs::file_size(p) > maxBytes)
        throw ApiError{400, "INVALID_INPUT", "File exceeds 1 MiB"};
    std::ifstream f(p, std::ios::binary);
    f.exceptions(std::ios::badbit);
    if (!f)
        throw std::runtime_error("read");
    std::string result;
    char c;
    while (f.get(c)) {
        if (c == '\r') {
            if (f.peek() == '\n')
                f.get();
            c = '\n';
        }
        result += c;
    }
    return result;
}
void FileManager::save(const std::string &name, const std::string &text, bool overwrite) {
    auto p = pathFor(name);
    if (!overwrite && fs::exists(p))
        throw ApiError{409, "FILE_EXISTS", "Confirm overwrite"};
    auto tempDir = p.parent_path() / (".saving-" + name);
    if (!fs::create_directory(tempDir))
        throw std::runtime_error("temporary folder");
    auto temp = tempDir / "data";
    std::error_code ignored;
    try {
        std::ofstream out;
        out.exceptions(std::ios::failbit | std::ios::badbit);
        out.open(temp, std::ios::binary);
        out << text;
        out.close();
        if (!overwrite)
            fs::create_hard_link(temp, p);
        else {
#ifdef _WIN32
            if (!MoveFileExW(temp.c_str(), p.c_str(), MOVEFILE_REPLACE_EXISTING))
                throw std::runtime_error("save");
#else
            fs::rename(temp, p);
#endif
        }
    } catch (...) {
        fs::remove(temp, ignored);
        fs::remove(tempDir, ignored);
        throw;
    }
    fs::remove(temp, ignored);
    fs::remove(tempDir, ignored);
}
