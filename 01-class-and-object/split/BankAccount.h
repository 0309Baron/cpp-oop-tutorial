#pragma once  // 避免同一個 header 被重複 include

#include <string>

// header 只放 declaration：這個 class 有什麼
class BankAccount {
public:
    BankAccount(const std::string& owner, int balance);

    void deposit(int amount);
    bool withdraw(int amount);
    int balance() const;

private:
    std::string owner_;
    int balance_;
};
