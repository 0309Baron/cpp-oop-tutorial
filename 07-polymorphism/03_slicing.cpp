// object slicing：pass by value 會把 derived 的部分切掉
#include <iostream>
#include <string>

class Animal {
public:
    virtual ~Animal() = default;
    virtual std::string speak() const { return "..."; }
};

class Dog : public Animal {
public:
    std::string speak() const override { return "Woof"; }
};

void byValue(Animal a) { std::cout << "by value:     " << a.speak() << "\n"; }
void byReference(const Animal& a) { std::cout << "by reference: " << a.speak() << "\n"; }
void byPointer(const Animal* a) { std::cout << "by pointer:   " << a->speak() << "\n"; }

int main() {
    Dog dog;
    byValue(dog);  // 只複製了 Animal 的部分，Dog 不見了
    byReference(dog);
    byPointer(&dog);
}
