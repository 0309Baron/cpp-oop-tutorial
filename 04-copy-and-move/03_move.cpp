// Move semantics：把資源「搬走」而不是複製（Rule of Five）
#include <algorithm>
#include <iostream>
#include <utility>

class IntArray {
public:
    explicit IntArray(int size) : size_(size), data_(new int[size]{}) {}
    ~IntArray() { delete[] data_; }

    IntArray(const IntArray& other)
        : size_(other.size_), data_(new int[other.size_]) {
        std::copy(other.data_, other.data_ + size_, data_);
        std::cout << "  copy constructor: allocate " << size_ << " ints\n";
    }

    IntArray& operator=(const IntArray& other) {
        std::cout << "  copy assignment: allocate " << other.size_ << " ints\n";
        if (this != &other) {
            int* newData = new int[other.size_];
            std::copy(other.data_, other.data_ + other.size_, newData);
            delete[] data_;
            data_ = newData;
            size_ = other.size_;
        }
        return *this;
    }

    // 4. move constructor：接手對方的 pointer，再把對方清空
    IntArray(IntArray&& other) noexcept
        : size_(std::exchange(other.size_, 0)),
          data_(std::exchange(other.data_, nullptr)) {
        std::cout << "  move constructor: no allocation\n";
    }

    // 5. move assignment operator
    IntArray& operator=(IntArray&& other) noexcept {
        std::cout << "  move assignment: no allocation\n";
        if (this != &other) {
            delete[] data_;
            size_ = std::exchange(other.size_, 0);
            data_ = std::exchange(other.data_, nullptr);
        }
        return *this;
    }

    int size() const { return size_; }

private:
    int size_;
    int* data_;
};

int main() {
    IntArray a(1000000);

    std::cout << "IntArray b = a;\n";
    IntArray b = a;

    std::cout << "IntArray c = std::move(a);\n";
    IntArray c = std::move(a);
    std::cout << "  a.size()=" << a.size() << " c.size()=" << c.size() << "\n";

    std::cout << "b = IntArray(5);\n";
    b = IntArray(5);  // 右邊是暫時的 object，自動選擇 move
    std::cout << "  b.size()=" << b.size() << "\n";
}
