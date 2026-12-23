// dynamic_cast：執行時檢查 object 的實際型別
#include <iostream>
#include <memory>
#include <vector>

class Animal {
public:
    virtual ~Animal() = default;
    virtual void speak() const = 0;
};

class Dog : public Animal {
public:
    void speak() const override { std::cout << "Woof\n"; }
    void fetch() const { std::cout << "  (fetches the ball)\n"; }  // Dog 才有
};

class Cat : public Animal {
public:
    void speak() const override { std::cout << "Meow\n"; }
};

int main() {
    std::vector<std::unique_ptr<Animal>> animals;
    animals.push_back(std::make_unique<Dog>());
    animals.push_back(std::make_unique<Cat>());

    for (const auto& a : animals) {
        a->speak();
        // 轉型失敗時得到 nullptr
        if (const Dog* dog = dynamic_cast<const Dog*>(a.get())) {
            dog->fetch();
        }
    }
}
