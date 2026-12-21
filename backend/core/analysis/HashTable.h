#pragma once
#include <string>
#include <utility>
#include <vector>
class HashTable {
  public:
    void insertWord(const std::string &word);
    int getFrequency(const std::string &word) const;
    std::vector<std::pair<std::string, int>> entries() const;

  private:
    using Entry = std::pair<std::string, int>;
    std::vector<std::vector<Entry>> buckets = std::vector<std::vector<Entry>>(101);
};
