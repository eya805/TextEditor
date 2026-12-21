#include "EditorService.h"
#include "../FileManager.h"
namespace {
// For valid UTF-8, each leading byte starts a code point.
// Four-byte code points occupy two UTF-16 units.
int units(const std::string &s) {
    int n = 0;
    for (unsigned char c : s)
        if ((c & 192) != 128)
            n += c >= 240 ? 2 : 1;
    return n;
}
void checkSize(size_t bytes) {
    if (bytes > maxBytes)
        throw ApiError{400, "INVALID_INPUT", "Document exceeds 1 MiB"};
}
} // namespace
Json EditorService::state() const {
    return {{"success", true},
            {"text", document.getText()},
            {"cursor", cursor},
            {"canUndo", history.canUndo()},
            {"canRedo", history.canRedo()}};
}
Json EditorService::edit(int position, int count, const std::string &text) {
    auto old = document.slice(position, count);
    if (old != text) {
        checkSize(document.getText().size() - old.size() + text.size());
        // Stage the history node first. Commit needs no allocation.
        Stack<Action> pending;
        pending.push({position, old, text});
        document.replace(position, count, text);
        history.commit(pending);
    }
    cursor = position + units(text);
    return state();
}
Json EditorService::replay(bool redo) {
    if (redo && !history.canRedo())
        throw ApiError{409, "NOTHING_TO_REDO", "Nothing to redo"};
    if (!redo && !history.canUndo())
        throw ApiError{409, "NOTHING_TO_UNDO", "Nothing to undo"};
    const Action &a = history.peek(redo);
    const auto &remove = redo ? a.oldText : a.newText;
    const auto &insert = redo ? a.newText : a.oldText;
    document.replace(a.position, units(remove), insert);
    cursor = a.position + units(insert);
    history.transfer(redo);
    return state();
}
Json EditorService::replace(const Json &b) {
    auto before = document.getText();
    std::string from = b["oldText"], to = b["newText"];
    bool all = b["replaceAll"], sensitive = b["caseSensitive"];
    size_t count = analysis.search(before, from, sensitive).size();
    if (!all && count)
        count = 1;
    if (to.size() > from.size() && count > (maxBytes - before.size()) / (to.size() - from.size()))
        throw ApiError{400, "INVALID_INPUT", "Replacement too large"};
    auto after = analysis.replace(before, from, to, all, sensitive);
    Json result = before == after ? state() : edit(0, document.getLength(), after);
    result["replacedCount"] = count;
    return result;
}
Json EditorService::run(const std::string &op, const Json &b) {
    std::lock_guard<std::mutex> lock(mutex);
    if (op == "health")
        return {{"success", true}, {"message", "Server is running"}};
    if (op == "text")
        return state();
    if (op == "insert")
        return edit(b["position"], b.value("deleteLength", 0), b["text"]);
    if (op == "delete")
        return edit(b["position"], b["length"], "");
    if (op == "undo" || op == "redo")
        return replay(op == "redo");
    if (op == "replace")
        return replace(b);
    if (op == "new" || op == "open") {
        std::string text = op == "new" ? "" : FileManager::open(b["filename"]);
        document.replace(0, document.getLength(), text);
        cursor = 0;
        history.clear();
        auto result = state();
        if (op == "open")
            result["filename"] = b["filename"];
        return result;
    }
    if (op == "files")
        return {{"success", true}, {"files", FileManager::list()}};
    auto text = document.getText();
    if (op == "save") {
        FileManager::save(b["filename"], text, b["overwrite"]);
        return {
            {"success", true}, {"filename", b["filename"]}, {"message", "File saved successfully"}};
    }
    if (op == "search") {
        auto matches = analysis.search(text, b["query"], b["caseSensitive"]);
        return {{"success", true}, {"count", matches.size()}, {"positions", matches}};
    }
    if (op == "stats")
        return {{"success", true},
                {"characters", analysis.countCharacters(text)},
                {"words", analysis.countWords(text)},
                {"lines", analysis.countLines(text)},
                {"spaces", analysis.countSpaces(text)}};
    if (op == "frequency") {
        Json frequencies = Json::object();
        for (auto &entry : analysis.wordFrequency(text).entries())
            frequencies[entry.first] = entry.second;
        return {{"success", true}, {"frequency", frequencies}};
    }
    throw std::logic_error("unknown operation");
}
