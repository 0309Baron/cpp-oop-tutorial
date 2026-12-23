// static member：屬於 class，不屬於任何一個 object
// friend：允許特定的外部 function 存取 private
#include <iostream>
#include <string>

class Order {
public:
    explicit Order(const std::string& item) : id_(nextId_++), item_(item) {}

    // static member function 沒有 this，只能使用 static data
    static int totalCreated() { return nextId_ - 1; }

    // 宣告 friend：這個 function 不是 member，但能看到 private
    friend void debugPrint(const Order& order);

private:
    inline static int nextId_ = 1;  // C++17：可以直接在 class 裡初始化
    int id_;
    std::string item_;
};

void debugPrint(const Order& order) {
    std::cout << "#" << order.id_ << " " << order.item_ << "\n";
}

int main() {
    std::cout << "created: " << Order::totalCreated() << "\n";

    Order a("coffee");
    Order b("bagel");
    debugPrint(a);
    debugPrint(b);

    std::cout << "created: " << Order::totalCreated() << "\n";
}
