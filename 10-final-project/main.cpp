#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>

#include "Portfolio.h"

int main() {
    std::cout << std::fixed << std::setprecision(2);

    Portfolio p("Amy", std::make_unique<FlatFee>(100));
    p.add(std::make_unique<Cash>(5000));
    p.add(std::make_unique<Stock>("ABC", 100, 50.0, 2.0));
    p.add(std::make_unique<Bond>("GOV10Y", 10000, 0.03));
    std::cout << p << "\n";

    std::cout << "ABC rises to 80, switch to 1% fee (minimum 50)\n";
    // find 回傳 Asset*，要用 Stock 才有的 setPrice 就得 downcast
    if (auto* stock = dynamic_cast<Stock*>(p.find("ABC"))) {
        stock->setPrice(80);
    }
    p.setFeePolicy(std::make_unique<PercentFee>(0.01, 50));
    std::cout << p << "\n";

    std::cout << "remove GOV10Y\n";
    p.remove("GOV10Y");
    std::cout << p << "\n";

    try {
        p.add(std::make_unique<Stock>("BAD", 10, -5.0, 0.0));
    } catch (const std::invalid_argument& e) {
        std::cout << "error: " << e.what() << "\n";
    }
    try {
        p.add(std::make_unique<Cash>(1));
    } catch (const std::invalid_argument& e) {
        std::cout << "error: " << e.what() << "\n";
    }
}
