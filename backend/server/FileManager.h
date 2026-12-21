#pragma once
#include <string>
#include <vector>
namespace FileManager {
std::string open(const std::string &name);
void save(const std::string &name, const std::string &text, bool overwrite);
std::vector<std::string> list();
} // namespace FileManager
