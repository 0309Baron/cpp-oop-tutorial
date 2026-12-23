// 各種 constructor 與 member initializer list
#include <iostream>
#include <string>

class Student {
public:
    // default constructor：沒有參數，delegate 給下面那個 constructor
    Student() : Student("Unknown", 0) {}

    // parameterized constructor，使用 member initializer list
    Student(const std::string& name, int score)
        : name_(name), score_(score) {}

    void print() const {
        std::cout << name_ << " (" << score_ << ")\n";
    }

private:
    std::string name_;
    int score_;
};

// const member 和 reference member 只能用 initializer list 設定
class Exam {
public:
    Exam(int fullMark, const Student& top) : fullMark_(fullMark), top_(top) {}

    void print() const {
        std::cout << "full mark " << fullMark_ << ", top: ";
        top_.print();
    }

private:
    const int fullMark_;
    const Student& top_;
};

// explicit：禁止編譯器偷偷把 int 轉成 Meter
class Meter {
public:
    explicit Meter(int value) : value_(value) {}
    int value() const { return value_; }

private:
    int value_;
};

void printLength(const Meter& m) { std::cout << m.value() << " m\n"; }

int main() {
    Student a;
    Student b("Amy", 95);
    Student c{"Bob", 88};  // 大括號寫法，效果相同
    a.print();
    b.print();
    c.print();

    Exam exam(100, b);
    exam.print();

    printLength(Meter(5));
    // printLength(5);  // compile error：constructor 是 explicit
}
