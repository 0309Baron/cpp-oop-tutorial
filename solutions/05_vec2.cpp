// Ch5 練習解答：二維向量 Vec2
#include <iostream>

class Vec2 {
public:
    Vec2(int x, int y) : x_(x), y_(y) {}

    Vec2& operator+=(const Vec2& rhs) {
        x_ += rhs.x_;
        y_ += rhs.y_;
        return *this;
    }

    Vec2& operator*=(int k) {
        x_ *= k;
        y_ *= k;
        return *this;
    }

    friend bool operator==(const Vec2& a, const Vec2& b) {
        return a.x_ == b.x_ && a.y_ == b.y_;
    }
    friend std::ostream& operator<<(std::ostream& os, const Vec2& v) {
        return os << "(" << v.x_ << ", " << v.y_ << ")";
    }

private:
    int x_;
    int y_;
};

Vec2 operator+(Vec2 lhs, const Vec2& rhs) { return lhs += rhs; }
Vec2 operator*(Vec2 v, int k) { return v *= k; }
Vec2 operator*(int k, Vec2 v) { return v *= k; }  // int 在左邊，只能是 non-member

int main() {
    Vec2 a(1, 2);
    Vec2 b(3, 4);
    std::cout << a + b << "\n";
    std::cout << a * 3 << " " << 3 * a << "\n";
    std::cout << std::boolalpha << (a + a == 2 * a) << "\n";
}
