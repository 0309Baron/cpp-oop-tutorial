// abstract class：只規定要做什麼，由 derived class 決定怎麼做
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Shape {
public:
    virtual ~Shape() = default;

    // = 0 代表 pure virtual function，有它的 class 就是 abstract class
    virtual double area() const = 0;
    virtual std::string name() const = 0;

    // abstract class 也可以有一般的 function，並使用 pure virtual function
    void print() const { std::cout << name() << " area = " << area() << "\n"; }
};

class Circle : public Shape {
public:
    explicit Circle(double r) : r_(r) {}
    double area() const override { return 3.14159 * r_ * r_; }
    std::string name() const override { return "Circle"; }

private:
    double r_;
};

class Rectangle : public Shape {
public:
    Rectangle(double w, double h) : w_(w), h_(h) {}
    double area() const override { return w_ * h_; }
    std::string name() const override { return "Rectangle"; }

private:
    double w_;
    double h_;
};

int main() {
    // Shape s;  // compile error：abstract class 不能建立 object

    // 要存不同型別的 object，必須存 pointer（Ch8 會細講 unique_ptr）
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(2));
    shapes.push_back(std::make_unique<Rectangle>(3, 4));

    double total = 0;
    for (const auto& shape : shapes) {
        shape->print();
        total += shape->area();
    }
    std::cout << "total = " << total << "\n";
}
