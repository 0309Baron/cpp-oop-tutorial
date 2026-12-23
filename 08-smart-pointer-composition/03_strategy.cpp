// composition over inheritance：把會變的行為抽成一個 member（Strategy pattern）
#include <iostream>
#include <memory>
#include <utility>

class DiscountPolicy {
public:
    virtual ~DiscountPolicy() = default;
    virtual double apply(double price) const = 0;
};

class NoDiscount : public DiscountPolicy {
public:
    double apply(double price) const override { return price; }
};

class PercentOff : public DiscountPolicy {
public:
    explicit PercentOff(double percent) : percent_(percent) {}
    double apply(double price) const override { return price * (100 - percent_) / 100; }

private:
    double percent_;
};

// Cart「有一個」DiscountPolicy，而不是做出 StudentCart、VipCart 等 subclass
class Cart {
public:
    explicit Cart(std::unique_ptr<DiscountPolicy> policy) : policy_(std::move(policy)) {}

    void add(double price) { total_ += price; }
    void setPolicy(std::unique_ptr<DiscountPolicy> policy) { policy_ = std::move(policy); }
    double checkout() const { return policy_->apply(total_); }

private:
    double total_ = 0;
    std::unique_ptr<DiscountPolicy> policy_;
};

int main() {
    Cart cart(std::make_unique<NoDiscount>());
    cart.add(100);
    cart.add(50);
    std::cout << "normal:  " << cart.checkout() << "\n";

    cart.setPolicy(std::make_unique<PercentOff>(20));  // 執行時換掉行為
    std::cout << "20% off: " << cart.checkout() << "\n";
}
