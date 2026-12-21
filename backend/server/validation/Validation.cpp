#include "Validation.h"
#include <climits>
#include <regex>
bool Validation::filename(const std::string &name) {
    static const std::regex format(R"([a-zA-Z0-9_-]{1,64}\.txt)");
    static const std::regex reserved(R"((CON|PRN|AUX|NUL|COM[0-9]|LPT[0-9])\.txt)",
                                     std::regex::icase);
    return name.size() <= 68 && std::regex_match(name, format) && !std::regex_match(name, reserved);
}
void Validation::check(const std::string &op, const Json &b) {
    auto require = [](bool ok) {
        if (!ok)
            throw ApiError{400, "INVALID_INPUT", "Check request fields and types"};
    };
    require(b.is_object());
    auto number = [&](const char *k, int min = 0) {
        require(b.contains(k) && b[k].is_number_integer() && b[k] >= min && b[k] <= INT_MAX);
    };
    auto stringField = [&](const char *k, bool allowEmpty = false) {
        require(b.contains(k) && b[k].is_string() && (allowEmpty || b[k] != ""));
    };
    auto flag = [&](const char *k) { require(b.contains(k) && b[k].is_boolean()); };
    if (op == "insert") {
        number("position");
        stringField("text");
        if (b.contains("deleteLength"))
            number("deleteLength");
        require(b.size() == 2 + b.count("deleteLength"));
    } else if (op == "delete") {
        number("position");
        number("length", 1);
        require(b.size() == 2);
    } else if (op == "search") {
        stringField("query");
        flag("caseSensitive");
        require(b.size() == 2);
    } else if (op == "replace") {
        stringField("oldText");
        stringField("newText", true);
        flag("replaceAll");
        flag("caseSensitive");
        require(b.size() == 4);
    } else if (op == "open" || op == "save") {
        stringField("filename", true);
        if (!filename(b["filename"]))
            throw ApiError{400, "INVALID_FILENAME", "Use a simple .txt name"};
        if (op == "save")
            flag("overwrite");
        require(b.size() == (op == "save" ? 2 : 1));
    } else
        require(b.empty());
}
