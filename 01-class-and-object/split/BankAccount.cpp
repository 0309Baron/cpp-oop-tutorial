#include "BankAccount.h"

// source 放 definition：每個 function 怎麼做
// BankAccount:: 表示「這是 BankAccount 的 member function」
BankAccount::BankAccount(const std::string& owner, int balance)
    : owner_(owner), balance_(balance) {}

void BankAccount::deposit(int amount) {
    if (amount > 0) {
        balance_ += amount;
    }
}

bool BankAccount::withdraw(int amount) {
    if (amount <= 0 || amount > balance_) {
        return false;
    }
    balance_ -= amount;
    return true;
}

int BankAccount::balance() const {
    return balance_;
}
