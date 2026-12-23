#pragma once

#include <iosfwd>
#include <string>

// abstract class：所有資產共同的 interface
class Asset {
public:
    explicit Asset(const std::string& name);
    virtual ~Asset() = default;

    const std::string& name() const;

    virtual std::string type() const = 0;
    virtual double marketValue() const = 0;
    virtual double yearlyIncome() const = 0;

private:
    std::string name_;
};

class Cash : public Asset {
public:
    explicit Cash(double amount);

    std::string type() const override;
    double marketValue() const override;
    double yearlyIncome() const override;

private:
    double amount_;
};

class Stock : public Asset {
public:
    Stock(const std::string& symbol, int shares, double price, double dividendPerShare);

    std::string type() const override;
    double marketValue() const override;
    double yearlyIncome() const override;

    void setPrice(double price);  // 只有 Stock 才有的操作

private:
    int shares_;
    double price_;
    double dividendPerShare_;
};

class Bond : public Asset {
public:
    // couponRate 用小數表示，例如 0.05 代表 5%
    Bond(const std::string& name, double faceValue, double couponRate);

    std::string type() const override;
    double marketValue() const override;
    double yearlyIncome() const override;

private:
    double faceValue_;
    double couponRate_;
};

// 只寫一次就支援所有 derived class，因為裡面呼叫的是 virtual function
std::ostream& operator<<(std::ostream& os, const Asset& asset);
