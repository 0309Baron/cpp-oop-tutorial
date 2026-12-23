// 透過 base pointer 刪除 derived object 時，destructor 必須是 virtual
#include <iostream>

class Base {
public:
    Base() { std::cout << "  + Base\n"; }
    virtual ~Base() { std::cout << "  - Base\n"; }
};

class Derived : public Base {
public:
    Derived() : data_(new int[100]) { std::cout << "  + Derived (allocate)\n"; }
    ~Derived() override {
        delete[] data_;
        std::cout << "  - Derived (free)\n";
    }

    Derived(const Derived&) = delete;
    Derived& operator=(const Derived&) = delete;

private:
    int* data_;
};

int main() {
    Base* p = new Derived;
    delete p;  // 因為是 virtual，會先執行 ~Derived 再執行 ~Base
}
