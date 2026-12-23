// 編譯器自動產生的 copy 只會複製 pointer 的值（shallow copy）
#include <iostream>

class ShallowArray {
public:
    explicit ShallowArray(int size) : size_(size), data_(new int[size]{}) {}

    void set(int i, int value) { data_[i] = value; }
    int get(int i) const { return data_[i]; }
    int size() const { return size_; }

    // 為了讓示範不要 crash，這裡刻意不寫 destructor，改成手動釋放。
    // 如果把 delete[] 寫進 destructor，a 和 b 會把同一塊 memory 釋放兩次。
    void release() {
        delete[] data_;
        data_ = nullptr;
    }

private:
    int size_;
    int* data_;
};

int main() {
    ShallowArray a(3);
    a.set(0, 10);

    ShallowArray b = a;  // 只複製了 address，兩者共用同一塊 memory
    b.set(0, 999);

    std::cout << "a[0] = " << a.get(0) << "  (changed through b!)\n";
    std::cout << "b[0] = " << b.get(0) << "\n";

    a.release();  // 只能釋放一次，此後 b 的 pointer 也失效了
}
