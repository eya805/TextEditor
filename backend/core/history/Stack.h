#pragma once
#include <stdexcept>
#include <utility>

template <typename T> class Stack {
    struct Node {
        T value;
        Node *next;
    };
    Node *top = nullptr;

  public:
    Stack() = default;
    Stack(const Stack &) = delete;
    Stack &operator=(const Stack &) = delete;
    ~Stack() { clear(); }
    bool empty() const { return !top; }
    void push(const T &value) { top = new Node{value, top}; }
    const T &peek() const {
        if (empty())
            throw std::underflow_error("empty stack");
        return top->value;
    }
    T pop() {
        if (empty())
            throw std::underflow_error("empty stack");
        Node *old = top;
        T result = std::move(old->value);
        top = old->next;
        delete old;
        return result;
    }
    void transferTo(Stack &other) {
        if (empty())
            throw std::underflow_error("empty stack");
        Node *moved = top;
        top = top->next;
        moved->next = other.top;
        other.top = moved;
    }
    void clear() {
        while (top)
            pop();
    }
};
