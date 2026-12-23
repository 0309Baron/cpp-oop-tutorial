// Ch4 練習解答：同一個 class 的兩種寫法
#include <cstring>
#include <iostream>
#include <string>

// 寫法一：自己管理 memory，需要 Rule of Three
class Text {
public:
    explicit Text(const char* s) : data_(duplicate(s)) {}
    ~Text() { delete[] data_; }

    Text(const Text& other) : data_(duplicate(other.data_)) {}

    Text& operator=(const Text& other) {
        if (this != &other) {
            char* newData = duplicate(other.data_);
            delete[] data_;
            data_ = newData;
        }
        return *this;
    }

    void setFirst(char c) {
        if (data_[0] != '\0') {
            data_[0] = c;
        }
    }
    const char* get() const { return data_; }

private:
    static char* duplicate(const char* s) {
        char* copy = new char[std::strlen(s) + 1];  // +1 留給結尾的 '\0'
        std::strcpy(copy, s);
        return copy;
    }
    char* data_;
};

// 寫法二：交給 std::string，Rule of Zero
class SimpleText {
public:
    explicit SimpleText(const std::string& s) : data_(s) {}

    void setFirst(char c) {
        if (!data_.empty()) {
            data_[0] = c;
        }
    }
    const std::string& get() const { return data_; }

private:
    std::string data_;
};

// 兩個 class 的 interface 相同，可以用同一段程式測試（template 在 Ch9 介紹）
template <typename T>
void test() {
    T a("cat");
    T b = a;  // copy constructor
    b.setFirst('b');
    T c("");
    c = a;  // copy assignment
    c.setFirst('h');
    std::cout << a.get() << " " << b.get() << " " << c.get() << "\n";
}

int main() {
    test<Text>();
    test<SimpleText>();
}
