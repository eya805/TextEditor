#include "LinkedList.h"
#include <stdexcept>
#include <vector>

namespace {

int utf16Units(char32_t cp) {
    return (cp <= 0xFFFF) ? 1 : 2;
}

std::vector<char32_t> decodeUtf8(const std::string& text) {
    std::vector<char32_t> cps;
    size_t i = 0;
    while (i < text.size()) {
        unsigned char c = static_cast<unsigned char>(text[i]);
        char32_t cp = 0;
        size_t extra = 0;

        if ((c & 0x80) == 0) {
            cp = c;
            extra = 0;
        } else if ((c & 0xE0) == 0xC0) {
            cp = c & 0x1F;
            extra = 1;
        } else if ((c & 0xF0) == 0xE0) {
            cp = c & 0x0F;
            extra = 2;
        } else if ((c & 0xF8) == 0xF0) {
            cp = c & 0x07;
            extra = 3;
        } else {
            throw std::invalid_argument("Invalid UTF-8 lead byte");
        }

        if (i + extra >= text.size()) {
            throw std::invalid_argument("Truncated UTF-8 sequence");
        }

        for (size_t k = 1; k <= extra; ++k) {
            unsigned char cont = static_cast<unsigned char>(text[i + k]);
            if ((cont & 0xC0) != 0x80) {
                throw std::invalid_argument("Invalid UTF-8 continuation byte");
            }
            cp = (cp << 6) | (cont & 0x3F);
        }

        if ((extra == 1 && cp < 0x80) ||
            (extra == 2 && cp < 0x800) ||
            (extra == 3 && cp < 0x10000) ||
            cp > 0x10FFFF ||
            (cp >= 0xD800 && cp <= 0xDFFF)) {
            throw std::invalid_argument("Invalid Unicode code point");
        }

        cps.push_back(cp);
        i += 1 + extra;
    }
    return cps;
}

void appendUtf8(std::string& out, char32_t cp) {
    if (cp <= 0x7F) {
        out.push_back(static_cast<char>(cp));
    } else if (cp <= 0x7FF) {
        out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    } else if (cp <= 0xFFFF) {
        out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    } else {
        out.push_back(static_cast<char>(0xF0 | (cp >> 18)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    }
}

} // namespace

LinkedList::~LinkedList() {
    clear();
}

// 1. إضافة نص في أي مكان
void LinkedList::insert(int position, const std::string& text) {
    if (position < 0 || position > length16) {
        throw std::out_of_range("Invalid insert position");
    }

    std::vector<char32_t> cps = decodeUtf8(text);
    if (cps.empty()) {
        return;
    }

    // تحديد الجار اليمين والجار الشمال مع التحقق من حدود UTF-16
    Node* rightNeighbor = nullptr;
    Node* leftNeighbor = nullptr;

    if (position == 0) {
        rightNeighbor = head;
    } else if (position == length16) {
        leftNeighbor = tail;
    } else {
        int acc = 0;
        Node* curr = head;
        while (curr && acc < position) {
            acc += utf16Units(curr->value);
            curr = curr->next;
        }
        if (acc != position) {
            throw std::out_of_range("Position splits a UTF-16 surrogate pair");
        }
        rightNeighbor = curr;
        leftNeighbor = curr ? curr->prev : tail;
    }

    // بناء سلسلة العقد الجديدة بالترتيب وحساب وحدات UTF-16 المضافة
    Node* firstNew = nullptr;
    Node* lastNew = nullptr;
    int addedUnits = 0;

    for (char32_t cp : cps) {
        Node* node = new Node{cp, lastNew, nullptr};
        if (!firstNew) {
            firstNew = node;
        } else {
            lastNew->next = node;
        }
        lastNew = node;
        addedUnits += utf16Units(cp);
    }

    // ربط أول وآخر عقدة بالجيران وتحديث head و tail
    firstNew->prev = leftNeighbor;
    if (leftNeighbor) {
        leftNeighbor->next = firstNew;
    } else {
        head = firstNew;
    }

    lastNew->next = rightNeighbor;
    if (rightNeighbor) {
        rightNeighbor->prev = lastNew;
    } else {
        tail = lastNew;
    }

    length16 += addedUnits;
}

// 2. حذف نص وإرجاعه
std::string LinkedList::remove(int position, int length) {
    if (position < 0 || position > length16 || length < 0 || length > length16 - position) {
        throw std::out_of_range("Invalid remove range");
    }

    if (length == 0) {
        return "";
    }

    int endPos = position + length;

    // إيجاد بداية ونهاية الحذف والتأكد من عدم تقسيم أي رمز UTF-16
    int acc = 0;
    Node* curr = head;
    while (curr && acc < position) {
        acc += utf16Units(curr->value);
        curr = curr->next;
    }
    if (acc != position) {
        throw std::out_of_range("Start position splits a UTF-16 surrogate pair");
    }

    Node* firstToDelete = curr;
    Node* leftNeighbor = firstToDelete ? firstToDelete->prev : nullptr;

    std::string removedText;
    while (curr && acc < endPos) {
        appendUtf8(removedText, curr->value);
        acc += utf16Units(curr->value);
        curr = curr->next;
    }
    if (acc != endPos) {
        throw std::out_of_range("End position splits a UTF-16 surrogate pair");
    }

    Node* rightNeighbor = curr;

    // وصل الجارين ببعض وتحديث head و tail قبل حذف العقد
    if (leftNeighbor) {
        leftNeighbor->next = rightNeighbor;
    } else {
        head = rightNeighbor;
    }

    if (rightNeighbor) {
        rightNeighbor->prev = leftNeighbor;
    } else {
        tail = leftNeighbor;
    }

    // تحرير العقد المحذوفة من الذاكرة
    Node* del = firstToDelete;
    while (del != rightNeighbor) {
        Node* nextNode = del->next;
        delete del;
        del = nextNode;
    }

    length16 -= length;
    return removedText;
}

// 3. تجميع النص
std::string LinkedList::getText() const {
    std::string result;
    Node* curr = head;
    while (curr) {
        appendUtf8(result, curr->value);
        curr = curr->next;
    }
    return result;
}

// 4. طول النص بوحدات المؤشر
int LinkedList::getLength() const {
    return length16;
}

// 5. تفريغ القائمة
void LinkedList::clear() {
    Node* curr = head;
    while (curr) {
        Node* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    head = nullptr;
    tail = nullptr;
    length16 = 0;
}
