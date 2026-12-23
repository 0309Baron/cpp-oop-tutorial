// class template：同一份程式碼套用在不同型別
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

template <typename T>
class Stack {
public:
    void push(const T& value) { data_.push_back(value); }

    T pop() {
        if (data_.empty()) {
            throw std::out_of_range("stack is empty");
        }
        T top = std::move(data_.back());
        data_.pop_back();
        return top;
    }

    bool empty() const { return data_.empty(); }
    std::size_t size() const;

private:
    std::vector<T> data_;
};

// 在 class 外面定義時，template 那行要再寫一次，class 名稱也要加 <T>
template <typename T>
std::size_t Stack<T>::size() const {
    return data_.size();
}

int main() {
    Stack<int> numbers;
    numbers.push(1);
    numbers.push(2);
    numbers.push(3);
    std::cout << "size = " << numbers.size() << "\n";
    while (!numbers.empty()) {
        std::cout << numbers.pop() << " ";
    }
    std::cout << "\n";

    Stack<std::string> words;
    words.push("hello");
    std::cout << words.pop() << "\n";
    try {
        words.pop();
    } catch (const std::out_of_range& e) {
        std::cout << "error: " << e.what() << "\n";
    }
}
