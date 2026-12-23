#include "Portfolio.h"

#include <algorithm>
#include <ostream>
#include <stdexcept>
#include <utility>

Portfolio::Portfolio(const std::string& owner, std::unique_ptr<FeePolicy> feePolicy)
    : owner_(owner) {
    setFeePolicy(std::move(feePolicy));
}

void Portfolio::add(std::unique_ptr<Asset> asset) {
    if (!asset) {
        throw std::invalid_argument("asset is null");
    }
    if (find(asset->name())) {
        throw std::invalid_argument("duplicate asset: " + asset->name());
    }
    assets_.push_back(std::move(asset));
}

bool Portfolio::remove(const std::string& name) {
    auto it = std::find_if(assets_.begin(), assets_.end(),
                           [&](const auto& a) { return a->name() == name; });
    if (it == assets_.end()) {
        return false;
    }
    assets_.erase(it);  // unique_ptr 消失，Asset 自動被 delete
    return true;
}

void Portfolio::setFeePolicy(std::unique_ptr<FeePolicy> feePolicy) {
    if (!feePolicy) {
        throw std::invalid_argument("fee policy is null");
    }
    feePolicy_ = std::move(feePolicy);
}

Asset* Portfolio::find(const std::string& name) {
    for (const auto& asset : assets_) {
        if (asset->name() == name) {
            return asset.get();
        }
    }
    return nullptr;
}

double Portfolio::totalValue() const {
    double total = 0;
    for (const auto& asset : assets_) {
        total += asset->marketValue();  // polymorphism：不需要知道是哪一種 Asset
    }
    return total;
}

double Portfolio::yearlyIncome() const {
    double total = 0;
    for (const auto& asset : assets_) {
        total += asset->yearlyIncome();
    }
    return total;
}

double Portfolio::yearlyFee() const { return feePolicy_->fee(totalValue()); }

std::ostream& operator<<(std::ostream& os, const Portfolio& p) {
    os << "Portfolio of " << p.owner_ << "\n";
    for (const auto& asset : p.assets_) {
        os << "  " << *asset << "\n";
    }
    return os << "  value " << p.totalValue()
              << ", income " << p.yearlyIncome()
              << ", fee " << p.yearlyFee() << "\n";
}
