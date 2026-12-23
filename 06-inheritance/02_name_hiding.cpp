// derived class 的同名 function 會「遮住」base class 的所有 overload
#include <iostream>
#include <string>

class Printer {
public:
    void print(int x) const { std::cout << "int: " << x << "\n"; }
    void print(const std::string& s) const { std::cout << "string: " << s << "\n"; }
};

class HidingPrinter : public Printer {
public:
    void print(double x) const { std::cout << "double: " << x << "\n"; }
};

class FixedPrinter : public Printer {
public:
    using Printer::print;  // 把 base class 的 overload 帶進來
    void print(double x) const { std::cout << "double: " << x << "\n"; }
};

int main() {
    HidingPrinter h;
    h.print(1);  // 呼叫的是 print(double)！
    // h.print(std::string("hi"));       // compile error：被遮住了
    h.Printer::print(std::string("hi"));  // 指名 base class 就可以

    FixedPrinter f;
    f.print(1);
    f.print(1.5);
    f.print(std::string("hi"));
}
