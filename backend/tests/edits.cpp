#include "../core/text/LinkedList.h"
#include <cassert>
#include <random>
#include <stdexcept>
int main() {
    std::mt19937 random(42);
    LinkedList list;
    std::string expected;
    for (int i = 0; i < 10000; i++) {
        int start = random() % (expected.size() + 1);
        int n = random() % (expected.size() - start + 1);
        std::string added(random() % 12, 'a' + random() % 26);
        assert(list.slice(start, n) == expected.substr(start, n));
        list.replace(start, n, added);
        expected.replace(start, n, added);
        assert(list.getText() == expected && list.getLength() == int(expected.size()));
    }
    list.clear();
    list.insert(0, "A😀ب");
    try {
        list.remove(1, 1);
        assert(false);
    } catch (const std::out_of_range &) {
    }
    assert(list.getLength() == 4 && list.getText() == "A😀ب");
    assert(list.remove(1, 2) == "😀");
    assert(list.getText() == "Aب");
}
