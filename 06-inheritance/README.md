# Ch6 Inheritance

**Inheritance** 讓 **derived class**（子類別）沿用 **base class**（父類別）的內容再擴充，表達的是 **is-a** 關係：Manager is an Employee。

**讀完這一章，你能夠：**

- 用 `public` inheritance 建立 is-a 關係
- 在 derived class 呼叫 base class 的 constructor 和 function
- 說明 name hiding 和 diamond problem
- 判斷該用 inheritance 還是 composition

## 1. 基本語法

範例：[`01_basic_inheritance.cpp`](01_basic_inheritance.cpp)

```cpp
class Manager : public Employee {     // 相當於 Java 的 extends
public:
    Manager(const std::string& name, int salary, int bonusMonths)
        : Employee(name, salary),     // 相當於 Java 的 super(name, salary)
          bonusMonths_(bonusMonths) {}
};
```

幾個重點：

- **`public` 不能漏**。`class Manager : Employee` 預設是 `private` inheritance，外界就不能把 `Manager` 當成 `Employee` 用。
- Derived class 不能碰 base class 的 `private` member，可以用 `protected` 和 `public`。
- C++ 沒有 `super` 關鍵字。要呼叫 base class 的版本，寫 `Employee::print()`。
- 建立時先 base 後 derived，消失時順序相反。就像蓋房子先打地基，拆的時候從屋頂開始。

```text
create
  + Employee
  + Manager
Hello, Amy
Amy, yearly 12000
  bonus 3000
destroy
  - Manager
  - Employee
```

> **`protected` data member 要少用。** 它等於把 data 開放給所有 derived class 隨意修改。範例的做法是 data 保持 `private`，只提供 `protected` 的 getter。

這裡的 `print()` 還**不是** polymorphism。透過 `Employee&` 呼叫時，執行的會是 `Employee` 的版本，下一章用 `virtual` 解決。

## 2. 三種 inheritance

| Base 的 member | `public` 繼承後 | `protected` 繼承後 | `private` 繼承後 |
|---|---|---|---|
| `public` | `public` | `protected` | `private` |
| `protected` | `protected` | `protected` | `private` |
| `private` | 不可存取 | 不可存取 | 不可存取 |

實務上幾乎只用 `public` inheritance，它才代表 is-a。

## 3. Name hiding

範例：[`02_name_hiding.cpp`](02_name_hiding.cpp)

只要 derived class 有同名的 function，base class 裡**所有**同名的 overload 都會被遮住，就算參數不同也一樣。Java 沒有這個行為。

```cpp
class FixedPrinter : public Printer {
public:
    using Printer::print;           // 把 base 的 overload 帶進來
    void print(double x) const;
};
```

```text
double: 1
string: hi
int: 1
double: 1.5
string: hi
```

注意第一行：`h.print(1)` 傳的是 `int`，卻呼叫了 `print(double)`，而且編譯器沒有警告。

## 4. Multiple inheritance 與 diamond problem

範例：[`03_multiple_inheritance.cpp`](03_multiple_inheritance.cpp)

C++ 允許一個 class 繼承多個 base class。如果兩個 parent 又有共同的 grandparent，就會出現 **diamond problem**：

```mermaid
flowchart BT
    Scanner --> Device
    Printer --> Device
    Copier --> Scanner
    Copier --> Printer
```

`Copier` 裡會有**兩份** `Device`，直接寫 `c.id` 會因為 ambiguous 而編譯失敗。讓中間那層改用 `virtual` inheritance，就只會留一份：

```cpp
struct VScanner : virtual Device {};
struct VPrinter : virtual Device {};
```

```text
without virtual: 1 2
with virtual:    7 7
```

實務上最安全的用法和 Java 的 interface 一樣：最多繼承一個有 data 的 class，其餘都是只有 pure virtual function 的 class（[Ch7](../07-polymorphism/README.md)）。

## 什麼時候該用 inheritance？

問自己：「所有能用 base class 的地方，換成 derived class 都合理嗎？」這就是 **Liskov Substitution Principle**。

- Manager 是 Employee：合理，用 inheritance。
- Car 有 Engine：這是 **has-a**，用 composition（[Ch8](../08-smart-pointer-composition/README.md)）。
- Square 是 Rectangle：數學上對，但如果 `Rectangle` 能單獨修改寬或高，`Square` 就會破壞預期，不適合繼承。

只是想重用程式碼，不是使用 inheritance 的好理由。

## 練習

### 觀念題

下面的程式會印出什麼？

```cpp
class Base {
public:
    Base() { std::cout << "1 "; }
    ~Base() { std::cout << "2 "; }
    void hello() const { std::cout << "Base "; }
};

class Derived : public Base {
public:
    Derived() { std::cout << "3 "; }
    ~Derived() { std::cout << "4 "; }
    void hello() const { std::cout << "Derived "; }
};

int main() {
    Derived d;
    Base& b = d;
    d.hello();
    b.hello();
}
```

<details>
<summary>看答案</summary>

```text
1 3 Derived Base 4 2
```

建立時先 base 後 derived，消失時相反。`hello()` 不是 `virtual`，所以呼叫哪一個版本取決於變數的型別：`b` 是 `Base&`，執行的就是 `Base` 的版本。下一章會說明怎麼改變這個行為。

</details>

### 實作題

寫一個 `Vehicle`（名稱、時速），再寫一個繼承它的 `ElectricCar`（多一個續航里程）：

- `Vehicle::hoursFor(km)`：行駛指定距離需要幾小時
- `ElectricCar::canReach(km)`：充飽電能不能到
- 兩者都有 `print()`，`ElectricCar` 的版本要重複利用 `Vehicle` 的版本

用這段程式測試：

```cpp
int main() {
    ElectricCar car("Volt", 100, 400);
    car.print();
    std::cout << "250 km takes " << car.hoursFor(250) << " hours\n";
    std::cout << std::boolalpha;
    std::cout << "reach 350 km: " << car.canReach(350) << "\n";
    std::cout << "reach 500 km: " << car.canReach(500) << "\n";
}
```

預期結果：

```text
Volt, 100 km/h
  range 400 km
250 km takes 2.5 hours
reach 350 km: true
reach 500 km: false
```

參考解答：[`06_vehicle.cpp`](../solutions/06_vehicle.cpp)。做法不只一種，結果正確、data 有保護好就可以。

---

[上一章：Operator Overloading](../05-operator-overloading/README.md)｜[回目錄](../README.md)｜[下一章：Polymorphism](../07-polymorphism/README.md)
