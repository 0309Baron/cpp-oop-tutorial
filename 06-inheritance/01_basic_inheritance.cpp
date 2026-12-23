// derived class 擴充 base class
#include <iostream>
#include <string>

class Employee {
public:
    Employee(const std::string& name, int salary)
        : name_(name), salary_(salary) {
        std::cout << "  + Employee\n";
    }
    ~Employee() { std::cout << "  - Employee\n"; }

    const std::string& name() const { return name_; }
    int yearlyPay() const { return salary_ * 12; }

    void print() const { std::cout << name_ << ", yearly " << yearlyPay() << "\n"; }

protected:
    int salary() const { return salary_; }  // 只開放給 derived class

private:
    std::string name_;
    int salary_;
};

class Manager : public Employee {
public:
    // base class 的部分要交給 base constructor 處理
    Manager(const std::string& name, int salary, int bonusMonths)
        : Employee(name, salary), bonusMonths_(bonusMonths) {
        std::cout << "  + Manager\n";
    }
    ~Manager() { std::cout << "  - Manager\n"; }

    int bonus() const { return salary() * bonusMonths_; }  // 可以用 protected

    void print() const {
        Employee::print();  // 呼叫 base class 的版本
        std::cout << "  bonus " << bonus() << "\n";
    }

private:
    int bonusMonths_;
};

// Manager 也是一種 Employee，可以傳進來
void greet(const Employee& e) { std::cout << "Hello, " << e.name() << "\n"; }

int main() {
    std::cout << "create\n";
    Manager m("Amy", 1000, 3);

    greet(m);
    m.print();

    // m.salary();  // compile error：protected 不開放給外部
    std::cout << "destroy\n";
}
