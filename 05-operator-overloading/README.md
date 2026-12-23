# Ch5 Operator Overloading

**Operator overloading** 讓自己的 class 能用 `+`、`==`、`<<` 這些符號。Java 沒有這個功能，Python 則是寫 `__add__`、`__eq__`。

本質上 operator 就是名字比較特別的 function，`a + b` 會被編譯器翻譯成下列其中一種：

```cpp
a.operator+(b)    // member function
operator+(a, b)   // non-member function
```

**讀完這一章，你能夠：**

- 把 operator 寫成 member 或 non-member，並說出理由
- 用 `+=` 實作 `+`
- 讓自己的 class 可以用 `std::cout <<` 輸出

## 1. 完整範例：Fraction

範例：[`01_fraction.cpp`](01_fraction.cpp)

標準做法是先寫 `+=`，再用它做出 `+`：

```cpp
// member：會修改自己
Fraction& operator+=(const Fraction& rhs);

// non-member：不修改原本的 object，回傳新的
Fraction operator+(Fraction lhs, const Fraction& rhs) { return lhs += rhs; }
```

```text
1/2 + 1/3 = 5/6
1/2 * 1/3 = 1/6
1 + 1/2 = 3/2
-1/2 = -1/2
2/4 == 1/2: true
1/3 < 1/2:  true
```

### Member 還是 non-member？

| Operator | 寫法 | 原因 |
|---|---|---|
| `=` `[]` `()` `->` | 一定要是 member | 語言規定 |
| `+=` `-=` `++` | member | 會修改自己 |
| `+` `*` `==` `<` | non-member | 讓左右兩邊都能做 implicit conversion |
| `<<` `>>` | 一定要是 non-member | 左邊是 `std::ostream`，你沒辦法改它的 class |

以 `1 + f` 為例：如果 `+` 是 member，就會變成 `1.operator+(f)`，但 `int` 沒有 member function，所以編譯不過。寫成 non-member 時，`1` 會先轉成 `Fraction(1)`。

### `operator<<`

這是最常寫的一個，格式固定，注意最後要回傳 `os`：

```cpp
friend std::ostream& operator<<(std::ostream& os, const Fraction& f) {
    os << f.num_ << "/" << f.den_;
    return os;   // 不回傳就不能串接 cout << a << b
}
```

它的地位相當於 Java 的 `toString()`、Python 的 `__str__`。

## 2. 其他常用的 operator

範例：[`02_special_operators.cpp`](02_special_operators.cpp)

**Subscript `[]`**：要回傳 reference，`s[0] = 90` 才能真的改到內容。通常寫 const 和非 const 兩個版本。

**Increment `++`**：

```cpp
Counter& operator++();     // prefix  ++c，回傳自己
Counter operator++(int);   // postfix c++，回傳舊值的副本
```

那個 `int` 只是用來區分兩者的記號，不會用到。Postfix 需要多複製一份舊值，所以 class 型別習慣寫 `++it` 而不是 `it++`。

**Function call `()`**：讓 object 可以像 function 一樣呼叫，稱為 **functor**。Lambda 背後就是編譯器幫你產生的 functor。

```text
s[0] = 90
s[5]: bad index
c++ returns 0
++c returns 2
pass(59) = 0
passed: 3
```

## 規則與建議

- 不能發明新符號（例如 `**`），也不能改變 precedence。
- `::`、`.`、`.*`、`?:`、`sizeof` 不能 overload。
- 不要 overload `&&` 和 `||`，會失去 short-circuit 的特性。
- 意義要符合直覺。如果讀的人需要猜 `a + b` 在做什麼，就改用有名字的 function。

> C++20 起，只要寫一個 `operator<=>` 就能自動得到所有比較，`!=` 也會由 `==` 自動產生。這份教材使用 C++17，所以分開寫。

## 練習

### 觀念題

為什麼下面的程式編譯不過？要怎麼修改？

```cpp
class Money {
public:
    Money(int v) : v_(v) {}
    Money operator+(const Money& rhs) const { return Money(v_ + rhs.v_); }
private:
    int v_;
};

int main() {
    Money a(10);
    Money b = a + 5;   // OK
    Money c = 5 + a;   // compile error
}
```

<details>
<summary>看答案</summary>

`+` 寫成 member 時，左邊必須是 `Money`。`a + 5` 可以把右邊的 `5` 轉成 `Money(5)`，但 `5 + a` 的左邊是 `int`，編譯器不會為了找 member function 去轉換它。

改成 non-member（這裡用 `friend` 存取 `v_`），左右兩邊就都能轉換：

```cpp
friend Money operator+(const Money& a, const Money& b) { return Money(a.v_ + b.v_); }
```

</details>

### 實作題

寫一個二維向量 `Vec2`（`x`、`y` 都是 `int`），支援：

- `a + b`
- `a * 3` 和 `3 * a`
- `a == b`
- `std::cout << a`，格式為 `(1, 2)`

用這段程式測試：

```cpp
int main() {
    Vec2 a(1, 2);
    Vec2 b(3, 4);
    std::cout << a + b << "\n";
    std::cout << a * 3 << " " << 3 * a << "\n";
    std::cout << std::boolalpha << (a + a == 2 * a) << "\n";
}
```

預期結果：

```text
(4, 6)
(3, 6) (3, 6)
true
```

參考解答：[`05_vec2.cpp`](../solutions/05_vec2.cpp)。做法不只一種，結果正確、data 有保護好就可以。

---

[上一章：Copy 與 Move](../04-copy-and-move/README.md)｜[回目錄](../README.md)｜[下一章：Inheritance](../06-inheritance/README.md)
