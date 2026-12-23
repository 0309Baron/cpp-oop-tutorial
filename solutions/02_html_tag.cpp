// Ch2 練習解答：用 RAII 保證 HTML tag 一定會關閉
#include <iostream>
#include <string>

class HtmlTag {
public:
    explicit HtmlTag(const std::string& name) : name_(name) {
        std::cout << "<" << name_ << ">\n";
    }
    ~HtmlTag() { std::cout << "</" << name_ << ">\n"; }

    // 複製的話，同一個 tag 會被關閉兩次，所以禁止
    HtmlTag(const HtmlTag&) = delete;
    HtmlTag& operator=(const HtmlTag&) = delete;

private:
    std::string name_;
};

int main() {
    HtmlTag list("ul");
    {
        HtmlTag item("li");
        std::cout << "Coffee\n";
    }
    {
        HtmlTag item("li");
        std::cout << "Tea\n";
    }
}
