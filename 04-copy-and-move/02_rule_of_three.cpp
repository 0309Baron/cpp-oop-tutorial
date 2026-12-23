// Rule of Three：自己管理資源時，這三個要一起寫
#include <algorithm>
#include <iostream>

class IntArray {
public:
    explicit IntArray(int size) : size_(size), data_(new int[size]{}) {}

    // 1. destructor
    ~IntArray() { delete[] data_; }

    // 2. copy constructor：配置新的 memory，再把內容複製過去
    IntArray(const IntArray& other)
        : size_(other.size_), data_(new int[other.size_]) {
        std::copy(other.data_, other.data_ + size_, data_);
        std::cout << "  copy constructor\n";
    }

    // 3. copy assignment operator：左邊已經有舊資源，要先處理
    IntArray& operator=(const IntArray& other) {
        std::cout << "  copy assignment\n";
        if (this != &other) {  // 防止 a = a
            int* newData = new int[other.size_];
            std::copy(other.data_, other.data_ + other.size_, newData);
            delete[] data_;
            data_ = newData;
            size_ = other.size_;
        }
        return *this;
    }

    void set(int i, int value) { data_[i] = value; }
    int get(int i) const { return data_[i]; }

private:
    int size_;
    int* data_;
};

int main() {
    IntArray a(3);
    a.set(0, 10);

    std::cout << "IntArray b = a;\n";
    IntArray b = a;  // b 是新的 object，呼叫 copy constructor
    b.set(0, 999);

    std::cout << "c = a;\n";
    IntArray c(1);
    c = a;  // c 已經存在，呼叫 copy assignment

    std::cout << "a[0]=" << a.get(0) << " b[0]=" << b.get(0)
              << " c[0]=" << c.get(0) << "\n";
}
