// 從 struct 到 class：為什麼要把 data 藏起來
#include <iostream>
#include <string>

// 寫法一：data 全部公開，任何人都能改成不合理的值
struct RawAccount {
    std::string owner;
    int balance;
};

// 寫法二：data 設為 private，只能透過 member function 操作
class BankAccount {
public:
    // constructor：建立 object 時自動執行（Ch2 會細講）
    BankAccount(const std::string& owner, int balance)
        : owner_(owner), balance_(balance) {}

    void deposit(int amount) {
        if (amount > 0) {
            balance_ += amount;
        }
    }

    bool withdraw(int amount) {
        if (amount <= 0 || amount > balance_) {
            return false;
        }
        balance_ -= amount;
        return true;
    }

    // 結尾的 const 表示這個 function 不會修改 object（Ch3 會細講）
    void print() const {
        std::cout << owner_ << ": " << balance_ << "\n";
    }

private:
    std::string owner_;
    int balance_;
};

int main() {
    RawAccount raw{"Amy", 100};
    raw.balance = -99999;  // 編譯器完全不會阻止
    std::cout << "RawAccount balance: " << raw.balance << "\n";

    BankAccount acc("Bob", 100);
    acc.deposit(50);
    acc.print();

    // acc.balance_ = -99999;  // compile error：balance_ 是 private

    if (!acc.withdraw(1000)) {
        std::cout << "withdraw(1000) rejected\n";
    }
    acc.print();
}
