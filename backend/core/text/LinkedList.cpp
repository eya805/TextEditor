#include "LinkedList.h"
#include <climits>
#include <stdexcept>

// A boundary points to the first node on its right. End of text is nullptr.
LinkedList::Node *LinkedList::at(int position) const {
    if (position < 0 || position > length)
        throw std::out_of_range("position");
    Node *node = head;
    if (position == length)
        return nullptr;
    while (position > 0) {
        position -= node->width();
        node = node->next;
    }
    if (position != 0)
        throw std::out_of_range("split emoji");
    return node;
}

void LinkedList::append(const std::string &s) {
    for (size_t i = 0; i < s.size();) {
        unsigned char c = s[i];
        int n = c < 128                ? 1
                : c >= 194 && c <= 223 ? 2
                : c >= 224 && c <= 239 ? 3
                : c >= 240 && c <= 244 ? 4
                                       : 0;
        if (!n || i + n > s.size())
            throw std::invalid_argument("UTF-8");
        for (int j = 1; j < n; j++)
            if ((s[i + j] & 192) != 128)
                throw std::invalid_argument("UTF-8");
        if (n >= 3) {
            unsigned char second = s[i + 1];
            if ((c == 224 && second < 160) || (c == 237 && second >= 160) ||
                (c == 240 && second < 144) || (c == 244 && second >= 144))
                throw std::invalid_argument("UTF-8");
        }
        Node *node = new Node{s.substr(i, n), tail, nullptr};
        if (tail)
            tail->next = node;
        else
            head = node;
        tail = node;
        length += node->width();
        i += n;
    }
}

std::string LinkedList::slice(int pos, int count) const {
    Node *start = at(pos);
    if (count < 0 || count > length - pos)
        throw std::out_of_range("length");
    Node *end = at(pos + count);
    std::string result;
    for (Node *p = start; p != end; p = p->next)
        result += p->symbol;
    return result;
}

// Allocate the replacement chain before unlinking anything.
void LinkedList::replace(int pos, int count, const std::string &text) {
    Node *first = at(pos);
    if (count < 0 || count > length - pos)
        throw std::out_of_range("length");
    Node *right = at(pos + count);
    Node *left = first ? first->prev : tail;
    LinkedList part;
    if (text.size() > size_t(INT_MAX - length + count))
        throw std::length_error("text");
    part.append(text);
    while (first != right) {
        Node *next = first->next;
        delete first;
        first = next;
    }
    Node *afterLeft = part.head ? part.head : right;
    Node *beforeRight = part.tail ? part.tail : left;
    if (left)
        left->next = afterLeft;
    else
        head = afterLeft;
    if (right)
        right->prev = beforeRight;
    else
        tail = beforeRight;
    if (part.head) {
        part.head->prev = left;
        part.tail->next = right;
    }
    length += part.length - count;
    part.head = part.tail = nullptr;
    part.length = 0;
}

void LinkedList::insert(int pos, const std::string &s) { replace(pos, 0, s); }
std::string LinkedList::remove(int pos, int count) {
    auto old = slice(pos, count);
    replace(pos, count, "");
    return old;
}
std::string LinkedList::getText() const { return slice(0, length); }
void LinkedList::clear() {
    while (head) {
        Node *next = head->next;
        delete head;
        head = next;
    }
    tail = nullptr;
    length = 0;
}
