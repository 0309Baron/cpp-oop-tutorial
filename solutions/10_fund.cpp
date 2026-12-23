// Ch10 練習解答：新增 Fund，Asset 和 Portfolio 都不用修改
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

#include "../10-final-project/Portfolio.h"

class Fund : public Asset {
public:
    // yieldRate 和 expenseRatio 都用小數表示，例如 0.04 代表 4%
    Fund(const std::string& name, double value, double yieldRate, double expenseRatio)
        : Asset(name), value_(value), yieldRate_(yieldRate), expenseRatio_(expenseRatio) {
        if (value <= 0 || yieldRate < 0 || expenseRatio < 0) {
            throw std::invalid_argument("invalid fund");
        }
    }

    std::string type() const override { return "Fund"; }
    double marketValue() const override { return value_; }
    double yearlyIncome() const override { return value_ * (yieldRate_ - expenseRatio_); }

private:
    double value_;
    double yieldRate_;
    double expenseRatio_;
};

int main() {
    std::cout << std::fixed << std::setprecision(2);
    Portfolio p("Amy", std::make_unique<FlatFee>(100));
    p.add(std::make_unique<Cash>(1000));
    p.add(std::make_unique<Fund>("GLOBAL", 20000, 0.04, 0.01));
    std::cout << p;
}
