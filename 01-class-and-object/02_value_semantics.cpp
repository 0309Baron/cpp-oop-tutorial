// C++ 的變數「就是」object 本身，不是指向 object 的 reference
// 這是從 Java / Python 轉過來最容易搞錯的地方
#include <iostream>

class Counter {
public:
    void increment() { ++value_; }
    int value() const { return value_; }

private:
    int value_ = 0;  // default member initializer
};

void byValue(Counter c) { c.increment(); }        // 改到的是副本
void byReference(Counter& c) { c.increment(); }   // 改到的是本尊
void byPointer(Counter* c) { c->increment(); }    // 改到的是本尊

int main() {
    Counter a;
    a.increment();

    Counter b = a;  // 複製出一個全新的 object
    b.increment();
    std::cout << "copy:      a=" << a.value() << " b=" << b.value() << "\n";

    Counter& r = a;  // r 是 a 的別名，這才像 Java 的 b = a
    r.increment();
    std::cout << "reference: a=" << a.value() << " r=" << r.value() << "\n";

    byValue(a);
    std::cout << "after byValue:     " << a.value() << "\n";
    byReference(a);
    std::cout << "after byReference: " << a.value() << "\n";
    byPointer(&a);
    std::cout << "after byPointer:   " << a.value() << "\n";
}
