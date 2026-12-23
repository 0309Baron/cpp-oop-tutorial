// 有沒有 virtual 的差別：static binding 與 dynamic binding
#include <iostream>

class Animal {
public:
    virtual ~Animal() = default;

    void name() const { std::cout << "Animal"; }              // 非 virtual
    virtual void speak() const { std::cout << "..."; }        // virtual
};

class Dog : public Animal {
public:
    void name() const { std::cout << "Dog"; }                 // 只是遮住 base 版本
    void speak() const override { std::cout << "Woof"; }      // 真正的 override
};

void introduce(const Animal& a) {
    a.name();  // 編譯時就決定：看變數型別 Animal
    std::cout << " says ";
    a.speak();  // 執行時才決定：看 object 實際型別
    std::cout << "\n";
}

int main() {
    Animal animal;
    Dog dog;
    introduce(animal);
    introduce(dog);
}
