#include "TextUtils.h"
#include <cstddef>
#include <string>
#include <vector>

namespace {

bool isWordSeparator(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f';
}

std::size_t utf8CharacterLength(const std::string &text, std::size_t index) {
    const unsigned char c = static_cast<unsigned char>(text[index]);

    std::size_t length = 1;

    if ((c & 0xE0) == 0xC0) {
        length = 2;
    } else if ((c & 0xF0) == 0xE0) {
        length = 3;
    } else if ((c & 0xF8) == 0xF0) {
        length = 4;
    }

    if (index + length > text.size()) {
        return 1;
    }

    for (std::size_t i = 1; i < length; ++i) {
        const unsigned char continuation = static_cast<unsigned char>(text[index + i]);

        if ((continuation & 0xC0) != 0x80) {
            return 1;
        }
    }

    return length;
}

std::size_t utf16CharacterLength(const std::string &text, std::size_t byteIndex) {
    return utf8CharacterLength(text, byteIndex) == 4 ? 2 : 1;
}

char foldAsciiCase(char c) {
    if (c >= 'A' && c <= 'Z') {
        return static_cast<char>(c - 'A' + 'a');
    }
    return c;
}
bool charactersEqual(char a, char b, bool caseSensitive) {
    if (caseSensitive) {
        return a == b;
    }
    return foldAsciiCase(a) == foldAsciiCase(b);
}
bool matchesAt(const std::string &text, const std::string &query, std::size_t position,
               bool caseSensitive) {
    if (position + query.size() > text.size()) {
        return false;
    }

    const std::size_t end = position + query.size();

    if (end < text.size()) {
        const unsigned char next = static_cast<unsigned char>(text[end]);

        if ((next & 0xC0) == 0x80) {
            return false;
        }
    }

    for (std::size_t i = 0; i < query.size(); ++i) {
        if (!charactersEqual(text[position + i], query[i], caseSensitive)) {
            return false;
        }
    }

    return true;
}

std::vector<std::size_t> findByteMatches(const std::string &text, const std::string &query,
                                         bool caseSensitive) {
    std::vector<std::size_t> matches;

    if (query.empty() || query.size() > text.size()) {
        return matches;
    }

    std::size_t position = 0;

    while (position + query.size() <= text.size()) {
        if (matchesAt(text, query, position, caseSensitive)) {
            matches.push_back(position);
            position += query.size();
        } else {
            position += utf8CharacterLength(text, position);
        }
    }

    return matches;
}

} // namespace

std::vector<int> TextUtils::search(const std::string &text, const std::string &query,
                                   bool caseSensitive) {
    std::vector<int> result;
    const auto matches = findByteMatches(text, query, caseSensitive);

    std::size_t i = 0;
    int offset = 0;
    for (std::size_t bytePosition : matches) {
        while (i < bytePosition) {
            offset += utf16CharacterLength(text, i);
            i += utf8CharacterLength(text, i);
        }
        result.push_back(offset);
    }

    return result;
}

std::string TextUtils::replace(const std::string &text, const std::string &oldText,
                               const std::string &newText, bool replaceAll, bool caseSensitive) {
    if (oldText.empty()) {
        return text;
    }

    const auto matches = findByteMatches(text, oldText, caseSensitive);

    if (matches.empty()) {
        return text;
    }

    std::string result;
    std::size_t copyFrom = 0;

    for (std::size_t position : matches) {
        result.append(text, copyFrom, position - copyFrom);
        result += newText;
        copyFrom = position + oldText.size();

        if (!replaceAll) {
            break;
        }
    }

    result.append(text, copyFrom, std::string::npos);
    return result;
}

int TextUtils::countWords(const std::string &text) {
    int count = 0;
    bool insideWord = false;

    for (char c : text) {
        if (isWordSeparator(c)) {
            insideWord = false;
        } else if (!insideWord) {
            ++count;
            insideWord = true;
        }
    }

    return count;
}

int TextUtils::countCharacters(const std::string &text) {
    int count = 0;

    for (std::size_t i = 0; i < text.size();) {
        i += utf8CharacterLength(text, i);
        ++count;
    }

    return count;
}

int TextUtils::countLines(const std::string &text) {
    if (text.empty()) {
        return 0;
    }

    int lines = 1;
    for (char c : text)
        if (c == '\n')
            ++lines;
    return lines;
}

int TextUtils::countSpaces(const std::string &text) {
    int count = 0;

    for (char c : text) {
        if (c == ' ') {
            ++count;
        }
    }

    return count;
}

HashTable TextUtils::wordFrequency(const std::string &text) {
    HashTable table;
    std::string word;

    for (char c : text) {
        if (isWordSeparator(c)) {
            if (!word.empty()) {
                table.insertWord(word);
                word.clear();
            }
        } else {
            word += c;
        }
    }

    if (!word.empty()) {
        table.insertWord(word);
    }

    return table;
}