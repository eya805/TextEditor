#pragma once
#include <string>
class LinkedList {
    struct Node {
        std::string symbol;
        Node *prev, *next;
        int width() const { return symbol.size() == 4 ? 2 : 1; }
    };
    Node *head = nullptr, *tail = nullptr;
    int length = 0;
    Node *at(int position) const;
    void append(const std::string &text);

  public:
    LinkedList() = default;
    LinkedList(const LinkedList &) = delete;
    LinkedList &operator=(const LinkedList &) = delete;
    ~LinkedList() { clear(); }
    void insert(int position, const std::string &text);
    std::string remove(int position, int length);
    std::string slice(int position, int count) const;
    void replace(int position, int count, const std::string &text);
    std::string getText() const;
    int getLength() const { return length; }
    void clear();
};
