// object 什麼時候誕生、什麼時候消失
#include <iostream>
#include <string>

class Tracer {
public:
    explicit Tracer(const std::string& name) : name_(name) {
        std::cout << "  + " << name_ << "\n";
    }
    ~Tracer() { std::cout << "  - " << name_ << "\n"; }

private:
    std::string name_;
};

int main() {
    std::cout << "enter main\n";
    Tracer a("a");

    std::cout << "enter block\n";
    {
        Tracer b("b");
        Tracer c("c");
        std::cout << "leaving block\n";
    }  // c 先消失，再來是 b（和建立順序相反）

    std::cout << "heap object\n";
    Tracer* p = new Tracer("heap");
    delete p;  // new 出來的 object 不會自動消失，必須自己 delete

    std::cout << "leaving main\n";
}
