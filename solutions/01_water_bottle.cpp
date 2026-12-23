// Ch1 練習解答：WaterBottle
#include <algorithm>
#include <iostream>

class WaterBottle {
public:
    explicit WaterBottle(int capacity) : capacity_(capacity) {}

    void fill(int ml) {
        if (ml > 0) {
            amount_ = std::min(amount_ + ml, capacity_);  // 滿了就不再增加
        }
    }

    // 回傳實際喝到的量，因為剩下的水可能不夠
    int drink(int ml) {
        int actual = std::clamp(ml, 0, amount_);
        amount_ -= actual;
        return actual;
    }

    int amount() const { return amount_; }

private:
    int capacity_;
    int amount_ = 0;
};

int main() {
    WaterBottle bottle(500);
    bottle.fill(300);
    bottle.fill(400);
    std::cout << "amount: " << bottle.amount() << "\n";
    std::cout << "drank:  " << bottle.drink(200) << "\n";
    std::cout << "drank:  " << bottle.drink(1000) << "\n";
    std::cout << "amount: " << bottle.amount() << "\n";
}
