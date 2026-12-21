#pragma once
#include "../validation/Validation.h"
#include "History.h"
#include "LinkedList.h"
#include "TextUtils.h"
#include <mutex>
class EditorService {
    LinkedList document;
    History history;
    TextUtils analysis;
    std::mutex mutex;
    int cursor = 0;
    Json state() const;
    Json edit(int position, int count, const std::string &text);
    Json replay(bool redo);
    Json replace(const Json &request);

  public:
    Json run(const std::string &op, const Json &request);
};
