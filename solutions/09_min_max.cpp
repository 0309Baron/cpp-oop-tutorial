// Ch9 練習解答：MinMax<T>
#include <iostream>
#include <string>

template <typename T>
class MinMax {
public:
    explicit MinMax(const T& first) : min_(first), max_(first) {}

    // 只用到 operator<，所以 T 只需要支援 <
    void add(const T& value) {
        if (value < min_) {
            min_ = value;
        }
        if (max_ < value) {
            max_ = value;
        }
    }

    const T& min() const { return min_; }
    const T& max() const { return max_; }

private:
    T min_;
    T max_;
};

int main() {
    MinMax<int> numbers(5);
    numbers.add(9);
    numbers.add(-2);
    std::cout << numbers.min() << " " << numbers.max() << "\n";

    MinMax<std::string> words("mango");
    words.add("apple");
    words.add("peach");
    std::cout << words.min() << " " << words.max() << "\n";
}
