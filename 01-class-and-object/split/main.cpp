#include <iostream>

#include "BankAccount.h"

int main() {
    BankAccount acc("Bob", 100);
    acc.deposit(50);
    acc.withdraw(30);
    std::cout << "balance = " << acc.balance() << "\n";
}
