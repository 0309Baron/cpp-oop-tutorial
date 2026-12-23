// template 也是一種 polymorphism，只是在編譯時決定
#include <iostream>

// 這兩個 class 沒有共同的 base class
class Duck {
public:
    void speak() const { std::cout << "Quack\n"; }
};

class Robot {
public:
    void speak() const { std::cout << "Beep\n"; }
};

// 只要 T 有 speak() 就能用，類似 Python 的 duck typing，但在編譯時檢查
template <typename T>
void introduce(const T& x) {
    x.speak();
}

int main() {
    introduce(Duck{});
    introduce(Robot{});
    // introduce(42);  // compile error：int 沒有 speak()
}
