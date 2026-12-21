#include "History.h"
void History::saveAction(const Action &a) {
    undoStack.push(a);
    redoStack.clear();
}
bool History::canUndo() const { return !undoStack.empty(); }
bool History::canRedo() const { return !redoStack.empty(); }
const Action &History::peek(bool redo) const { return redo ? redoStack.peek() : undoStack.peek(); }
void History::transfer(bool redo) {
    if (redo)
        redoStack.transferTo(undoStack);
    else
        undoStack.transferTo(redoStack);
}
Action History::undo() {
    Action a = peek(false);
    transfer(false);
    return a;
}
Action History::redo() {
    Action a = peek(true);
    transfer(true);
    return a;
}
void History::clear() {
    undoStack.clear();
    redoStack.clear();
}
