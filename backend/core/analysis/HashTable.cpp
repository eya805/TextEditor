#include "HashTable.h"
#include <functional>

void HashTable::insertWord(const std::string &word) {
    const std::size_t index = std::hash<std::string>{}(word) % buckets.size();
    auto &bucket = buckets[index];
    for (auto &entry : bucket) {
        if (entry.first == word) {
            ++entry.second;
            return;
        }
    }
    bucket.push_back({word, 1});
}
int HashTable::getFrequency(const std::string &word) const {
    const std::size_t index = std::hash<std::string>{}(word) % buckets.size();
    const auto &bucket = buckets[index];
    for (const auto &entry : bucket) {
        if (entry.first == word) {
            return entry.second;
        }
    }
    return 0;
}
std::vector<std::pair<std::string, int>> HashTable::entries() const {
    std::vector<std::pair<std::string, int>> result;
    for (const auto &bucket : buckets) {
        for (const auto &entry : bucket) {
            result.push_back(entry);
        }
    }
    return result;
}
