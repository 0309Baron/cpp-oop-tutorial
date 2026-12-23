// operator[]、++、operator()
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>

class Scores {
public:
    explicit Scores(int size) : data_(size) {}

    // 兩個版本：非 const 可以修改，const 只能讀取
    int& operator[](int i) { return data_[check(i)]; }
    const int& operator[](int i) const { return data_[check(i)]; }

private:
    int check(int i) const {
        if (i < 0 || i >= static_cast<int>(data_.size())) {
            throw std::out_of_range("bad index");
        }
        return i;
    }
    std::vector<int> data_;
};

class Counter {
public:
    // prefix ++c：先加再回傳自己
    Counter& operator++() {
        ++value_;
        return *this;
    }
    // postfix c++：多一個沒用到的 int 參數，只是為了和 prefix 區分
    Counter operator++(int) {
        Counter old = *this;
        ++value_;
        return old;
    }
    int value() const { return value_; }

private:
    int value_ = 0;
};

// function object（functor）：可以像 function 一樣呼叫，還能記住 state
class AtLeast {
public:
    explicit AtLeast(int limit) : limit_(limit) {}
    bool operator()(int x) const { return x >= limit_; }

private:
    int limit_;
};

int main() {
    Scores s(3);
    s[0] = 90;
    std::cout << "s[0] = " << s[0] << "\n";
    try {
        s[5] = 1;
    } catch (const std::out_of_range& e) {
        std::cout << "s[5]: " << e.what() << "\n";
    }

    Counter c;
    std::cout << "c++ returns " << (c++).value() << "\n";
    std::cout << "++c returns " << (++c).value() << "\n";

    std::vector<int> v{45, 60, 72, 88};
    AtLeast pass(60);
    std::cout << "pass(59) = " << pass(59) << "\n";
    std::cout << "passed: " << std::count_if(v.begin(), v.end(), pass) << "\n";
}
