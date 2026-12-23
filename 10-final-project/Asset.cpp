#include "Asset.h"

#include <iomanip>
#include <ostream>
#include <stdexcept>

namespace {
// 只在這個檔案使用的 helper
double requirePositive(double value, const std::string& what) {
    if (value <= 0) {
        throw std::invalid_argument(what + " must be positive");
    }
    return value;
}

double requireNonNegative(double value, const std::string& what) {
    if (value < 0) {
        throw std::invalid_argument(what + " must not be negative");
    }
    return value;
}
}  // namespace

// ---------- Asset ----------
Asset::Asset(const std::string& name) : name_(name) {
    if (name_.empty()) {
        throw std::invalid_argument("name must not be empty");
    }
}

const std::string& Asset::name() const { return name_; }

// ---------- Cash ----------
Cash::Cash(double amount)
    : Asset("Cash"), amount_(requireNonNegative(amount, "amount")) {}

std::string Cash::type() const { return "Cash"; }
double Cash::marketValue() const { return amount_; }
double Cash::yearlyIncome() const { return 0; }

// ---------- Stock ----------
Stock::Stock(const std::string& symbol, int shares, double price, double dividendPerShare)
    : Asset(symbol),
      shares_(shares),
      price_(requirePositive(price, "price")),
      dividendPerShare_(requireNonNegative(dividendPerShare, "dividend")) {
    if (shares <= 0) {
        throw std::invalid_argument("shares must be positive");
    }
}

std::string Stock::type() const { return "Stock"; }
double Stock::marketValue() const { return shares_ * price_; }
double Stock::yearlyIncome() const { return shares_ * dividendPerShare_; }
void Stock::setPrice(double price) { price_ = requirePositive(price, "price"); }

// ---------- Bond ----------
Bond::Bond(const std::string& name, double faceValue, double couponRate)
    : Asset(name),
      faceValue_(requirePositive(faceValue, "face value")),
      couponRate_(requireNonNegative(couponRate, "coupon rate")) {}

std::string Bond::type() const { return "Bond"; }
double Bond::marketValue() const { return faceValue_; }  // 簡化：直接用 face value
double Bond::yearlyIncome() const { return faceValue_ * couponRate_; }

// ---------- operator<< ----------
std::ostream& operator<<(std::ostream& os, const Asset& asset) {
    return os << std::left << std::setw(7) << asset.type()
              << std::setw(10) << asset.name()
              << std::right << std::setw(12) << asset.marketValue()
              << std::setw(10) << asset.yearlyIncome();
}
