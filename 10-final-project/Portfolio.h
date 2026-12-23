#pragma once

#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

#include "Asset.h"
#include "FeePolicy.h"

// Portfolio 擁有 (has-a) 許多 Asset 和一個 FeePolicy
// 成員都會自己管理資源，所以不用寫 destructor（Rule of Zero）
class Portfolio {
public:
    Portfolio(const std::string& owner, std::unique_ptr<FeePolicy> feePolicy);

    void add(std::unique_ptr<Asset> asset);
    bool remove(const std::string& name);
    void setFeePolicy(std::unique_ptr<FeePolicy> feePolicy);

    // 找不到時回傳 nullptr。回傳 raw pointer 表示「借你用，不給你 ownership」
    Asset* find(const std::string& name);

    double totalValue() const;
    double yearlyIncome() const;
    double yearlyFee() const;

    friend std::ostream& operator<<(std::ostream& os, const Portfolio& p);

private:
    std::string owner_;
    std::vector<std::unique_ptr<Asset>> assets_;
    std::unique_ptr<FeePolicy> feePolicy_;
};
