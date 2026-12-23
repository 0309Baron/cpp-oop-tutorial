// 讓自己的 class 可以用 +、*、==、<、<< 操作
#include <iostream>
#include <numeric>
#include <stdexcept>

class Fraction {
public:
    // 刻意不加 explicit，讓 int 可以自動轉成 Fraction，才能寫 1 + f
    Fraction(int num = 0, int den = 1) : num_(num), den_(den) {
        if (den_ == 0) {
            throw std::invalid_argument("denominator is zero");
        }
        if (den_ < 0) {  // 負號統一放在分子
            num_ = -num_;
            den_ = -den_;
        }
        int g = std::gcd(num_, den_);
        num_ /= g;
        den_ /= g;
    }

    // 會修改自己的 operator：寫成 member，回傳 *this
    Fraction& operator+=(const Fraction& rhs) {
        *this = Fraction(num_ * rhs.den_ + rhs.num_ * den_, den_ * rhs.den_);
        return *this;
    }

    Fraction& operator*=(const Fraction& rhs) {
        *this = Fraction(num_ * rhs.num_, den_ * rhs.den_);
        return *this;
    }

    // unary minus
    Fraction operator-() const { return Fraction(-num_, den_); }

    friend bool operator==(const Fraction& a, const Fraction& b) {
        return a.num_ == b.num_ && a.den_ == b.den_;
    }
    friend bool operator<(const Fraction& a, const Fraction& b) {
        return a.num_ * b.den_ < b.num_ * a.den_;
    }
    friend std::ostream& operator<<(std::ostream& os, const Fraction& f) {
        os << f.num_;
        if (f.den_ != 1) {
            os << "/" << f.den_;
        }
        return os;  // 回傳 os，才能繼續 << 下去
    }

private:
    int num_;
    int den_;
};

// 不修改自己的 operator：寫成 non-member，直接利用 +=
// lhs 用 pass by value，因為本來就需要一份副本
Fraction operator+(Fraction lhs, const Fraction& rhs) { return lhs += rhs; }
Fraction operator*(Fraction lhs, const Fraction& rhs) { return lhs *= rhs; }
bool operator!=(const Fraction& a, const Fraction& b) { return !(a == b); }

int main() {
    Fraction a(1, 2);
    Fraction b(1, 3);

    std::cout << a << " + " << b << " = " << a + b << "\n";
    std::cout << a << " * " << b << " = " << a * b << "\n";
    std::cout << "1 + " << a << " = " << 1 + a << "\n";
    std::cout << "-" << a << " = " << -a << "\n";

    std::cout << std::boolalpha;
    std::cout << "2/4 == 1/2: " << (Fraction(2, 4) == a) << "\n";
    std::cout << "1/3 < 1/2:  " << (b < a) << "\n";
}
