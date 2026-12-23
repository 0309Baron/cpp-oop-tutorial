#pragma once

#include <algorithm>

// Strategy pattern：管理費的算法可以替換
class FeePolicy {
public:
    virtual ~FeePolicy() = default;
    virtual double fee(double totalValue) const = 0;
};

class FlatFee : public FeePolicy {
public:
    explicit FlatFee(double amount) : amount_(amount) {}
    double fee(double) const override { return amount_; }

private:
    double amount_;
};

class PercentFee : public FeePolicy {
public:
    PercentFee(double rate, double minimum) : rate_(rate), minimum_(minimum) {}
    double fee(double totalValue) const override {
        return std::max(totalValue * rate_, minimum_);
    }

private:
    double rate_;
    double minimum_;
};
