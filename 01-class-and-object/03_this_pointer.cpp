// this：指向「目前這個 object」的 pointer
#include <iostream>

class Box {
public:
    // 回傳 *this 的 reference，就能把呼叫串起來（method chaining）
    Box& setWidth(int width) {
        this->width = width;  // 左邊是 member，右邊是 parameter
        return *this;
    }

    Box& setHeight(int height) {
        this->height = height;
        return *this;
    }

    int area() const { return width * height; }

    bool isSameObject(const Box& other) const { return this == &other; }

private:
    int width = 1;
    int height = 1;
};

int main() {
    Box box;
    box.setWidth(3).setHeight(4);
    std::cout << "area = " << box.area() << "\n";

    Box copy = box;
    std::cout << std::boolalpha;
    std::cout << "box vs box:  " << box.isSameObject(box) << "\n";
    std::cout << "box vs copy: " << box.isSameObject(copy) << "\n";
}
