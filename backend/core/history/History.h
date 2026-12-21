#pragma once
#include "Stack.h"
#include <string>
struct Action {
    int position;
    std::string oldText;
    std::string newText;
};

class History {
  public:
    const Action &peek(bool redo) const;
    void transfer(bool redo);
    void commit(Stack<Action> &pending) {
        pending.transferTo(undoStack);
        redoStack.clear();
    }
    void saveAction(const Action &action);
    Action undo();
    Action redo();
    bool canUndo() const;
    bool canRedo() const;
    void clear();

  private:
    Stack<Action> undoStack, redoStack;
};
