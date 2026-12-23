// Rule of Zero：把資源交給 std::vector 管理，五個都不用寫
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

class IntArray {
public:
    explicit IntArray(std::size_t size) : data_(size) {}

    void set(std::size_t i, int value) { data_[i] = value; }
    int get(std::size_t i) const { return data_[i]; }
    std::size_t size() const { return data_.size(); }

private:
    std::vector<int> data_;
};

int main() {
    IntArray a(3);
    a.set(0, 10);

    IntArray b = a;  // 自動 deep copy
    b.set(0, 999);
    std::cout << "a[0]=" << a.get(0) << " b[0]=" << b.get(0) << "\n";

    IntArray c = std::move(b);  // 自動 move
    std::cout << "c[0]=" << c.get(0) << " c.size()=" << c.size() << "\n";
}
