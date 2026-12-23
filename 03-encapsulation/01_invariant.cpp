// 用 private data 加上檢查，保證 object 永遠合理
#include <iostream>
#include <stdexcept>
#include <string>

class Stock {
public:
    Stock(const std::string& symbol, double price) : symbol_(symbol) {
        setPrice(price);  // 建立時也走同一套檢查
    }

    const std::string& symbol() const { return symbol_; }
    double price() const { return price_; }

    void setPrice(double price) {
        if (price <= 0) {
            throw std::invalid_argument("price must be positive");
        }
        price_ = price;
    }

    // symbol 沒有 setter：建立後就不該改變

private:
    std::string symbol_;
    double price_ = 0;
};

int main() {
    Stock s("ABC", 100);
    s.setPrice(105.5);
    std::cout << s.symbol() << " " << s.price() << "\n";

    try {
        s.setPrice(-1);
    } catch (const std::invalid_argument& e) {
        std::cout << "error: " << e.what() << "\n";
    }
    std::cout << "price is still " << s.price() << "\n";

    try {
        Stock bad("BAD", 0);
    } catch (const std::invalid_argument& e) {
        std::cout << "cannot construct: " << e.what() << "\n";
    }
}
