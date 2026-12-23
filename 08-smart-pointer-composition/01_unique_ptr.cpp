// unique_ptr：唯一的擁有者，離開 scope 自動 delete
#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Report {
public:
    explicit Report(const std::string& title) : title_(title) {
        std::cout << "  + " << title_ << "\n";
    }
    ~Report() { std::cout << "  - " << title_ << "\n"; }
    const std::string& title() const { return title_; }

private:
    std::string title_;
};

// 只是使用，不接手 ownership：收 reference 就好
void read(const Report& r) { std::cout << "  reading " << r.title() << "\n"; }

// 接手 ownership：收 unique_ptr by value
void archive(std::unique_ptr<Report> r) {
    std::cout << "  archiving " << r->title() << "\n";
}  // r 在這裡消失，Report 跟著被 delete

int main() {
    auto a = std::make_unique<Report>("A");
    auto b = std::make_unique<Report>("B");

    read(*a);

    // auto c = a;          // compile error：不能複製
    archive(std::move(a));  // 可以轉移
    std::cout << "a is " << (a ? "valid" : "null") << " after move\n";

    std::cout << "leaving main\n";
}
