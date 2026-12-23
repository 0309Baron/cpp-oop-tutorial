# C++ OOP Cheatsheet

## 術語中英對照

| 英文 | 中文 |
|---|---|
| class | 類別 |
| object | 物件 |
| data member | 資料成員 |
| member function | 成員函式 |
| constructor / destructor | 建構子 / 解構子 |
| encapsulation | 封裝 |
| inheritance | 繼承 |
| polymorphism | 多型 |
| abstraction | 抽象化 |
| base class / derived class | 基底類別 / 衍生類別（父類別 / 子類別） |
| pointer / reference | 指標 / 參考 |
| shallow copy / deep copy | 淺層複製 / 深層複製 |
| operator overloading | 運算子多載 |
| overload / override | 多載 / 覆寫 |
| virtual function | 虛擬函式 |
| pure virtual function | 純虛擬函式 |
| abstract class | 抽象類別 |
| static / dynamic binding | 靜態 / 動態繫結 |
| composition | 組合 |
| ownership | 所有權 |
| smart pointer | 智慧指標 |
| template / instantiation | 樣板（模板）/ 實體化 |
| invariant | 不變條件 |
| undefined behavior | 未定義行為 |
| memory leak | 記憶體洩漏 |
| scope / lifetime | 作用域 / 生命週期 |
| declaration / definition | 宣告 / 定義 |

## 標準 class 長相

```cpp
class Name {
public:
    explicit Name(int x) : x_(x) {}      // 單一參數加 explicit，用 initializer list

    int x() const { return x_; }         // 不修改 object 就加 const
    void setX(int x) { x_ = x; }

    friend std::ostream& operator<<(std::ostream& os, const Name& n) {
        return os << n.x_;
    }

private:
    int x_ = 0;                          // 給預設值
};                                       // 分號
```

## 標準 abstract class 長相

```cpp
class Shape {
public:
    virtual ~Shape() = default;          // virtual destructor
    virtual double area() const = 0;     // pure virtual function
};

class Circle : public Shape {            // public 不能漏
public:
    explicit Circle(double r) : r_(r) {}
    double area() const override { return 3.14159 * r_ * r_; }   // 一定寫 override
private:
    double r_;
};
```

## C++、Java、Python 對照

| 觀念 | C++ | Java | Python |
|---|---|---|---|
| 建立 object | `Foo a(1);` | `Foo a = new Foo(1);` | `a = Foo(1)` |
| `b = a` | 複製 object | 共用同一個 object | 共用同一個 object |
| 目前的 object | `this->x`（pointer） | `this.x` | `self.x` |
| Inheritance | `class B : public A` | `class B extends A` | `class B(A):` |
| 呼叫 base constructor | `: A(x)` | `super(x);` | `super().__init__(x)` |
| 呼叫 base method | `A::f();` | `super.f();` | `super().f()` |
| Dynamic binding | 要寫 `virtual` | 預設就是 | 預設就是 |
| Abstract method | `virtual void f() = 0;` | `abstract void f();` | `@abstractmethod` |
| Interface | 只有 pure virtual 的 class | `interface` | ABC 或 Protocol |
| 禁止 override | `final` | `final` | 無強制機制（`@final` 供工具檢查） |
| 轉成字串輸出 | `operator<<` | `toString()` | `__str__` |
| 相等比較 | overload `operator==` | override `equals()` | `__eq__` |
| 釋放資源 | destructor（自動，時間確定） | try-with-resources | `with` |
| Memory 管理 | RAII、smart pointer | garbage collection | reference counting 加 GC |
| Multiple inheritance | 支援 | 只有 interface | 支援 |

## 五個特殊 member function

| 名稱 | Signature | 觸發時機 |
|---|---|---|
| Destructor | `~T()` | object 消失 |
| Copy constructor | `T(const T&)` | `T b = a;` |
| Copy assignment | `T& operator=(const T&)` | `b = a;` |
| Move constructor | `T(T&&) noexcept` | `T b = std::move(a);` |
| Move assignment | `T& operator=(T&&) noexcept` | `b = std::move(a);` |

- **Rule of Zero**：member 都能自己管理資源，就一個都不寫。
- **Rule of Three / Five**：必須自己管理 raw resource，就全部寫。

## 編譯時的錯誤訊息

| 看到的訊息（g++） | 通常的原因 |
|---|---|
| `undefined reference to 'Foo::bar()'` | 只有 declaration 沒有 definition，或編譯時漏了某個 `.cpp` |
| `undefined reference to 'vtable for Foo'` | 有 virtual function 沒寫 definition，常見是忘了 `= 0` 或 destructor 沒實作 |
| `cannot declare variable 's' to be of abstract type 'Shape'` | 有 pure virtual function 還沒 override |
| `passing 'const Foo' as 'this' argument discards qualifiers` | 對 const object 呼叫了沒加 `const` 的 function |
| `marked 'override', but does not override` | signature 和 base class 不一致，常見是少了 `const` |
| `no matching function for call to 'Foo::Foo()'` | 沒有 default constructor |
| `use of deleted function` | 想複製不能複製的東西，例如 `unique_ptr`，試試 `std::move` |
| `'int Foo::x_' is private within this context` | 從外部存取 `private` member |

## 寫完 class 的檢查清單

- [ ] Data member 都是 `private`
- [ ] 不修改 object 的 function 都有 `const`
- [ ] 參數用 `const T&`（小型別除外）
- [ ] 單一參數的 constructor 有 `explicit`
- [ ] 使用 member initializer list，順序和宣告一致
- [ ] 有 virtual function 就有 virtual destructor
- [ ] Override 都有寫 `override`
- [ ] 沒有手動的 `new` 和 `delete`

---

[回目錄](README.md)
