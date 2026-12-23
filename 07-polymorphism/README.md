# Ch7 Polymorphism

**Polymorphism** 讓同一行程式 `shape->area()`，依照 object 的實際型別執行不同的行為。新增一種 `Shape` 時，使用它的程式碼完全不用改。

**讀完這一章，你能夠：**

- 用 `virtual` 和 `override` 寫出 polymorphism
- 設計 abstract class
- 避開 object slicing 和缺少 virtual destructor 的問題

## 1. `virtual` 與 `override`

範例：[`01_virtual.cpp`](01_virtual.cpp)

Java 的 method 預設就是 virtual，C++ 則**必須自己寫** `virtual`：

| | 決定時機 | 依據 |
|---|---|---|
| 非 `virtual`（**static binding**） | 編譯時 | 變數的型別 |
| `virtual`（**dynamic binding**） | 執行時 | object 的實際型別 |

```text
Animal says ...
Animal says Woof
```

第二行印出 `Animal says Woof`：同一個 `dog`，`name()` 沒有 `virtual` 所以走 base 版本，`speak()` 有 `virtual` 所以走 `Dog` 版本。

Polymorphism 要成立，兩個條件缺一不可：

1. Base class 的 function 是 `virtual`
2. 透過 **pointer 或 reference** 呼叫

### 一定要寫 `override`

`override` 不是必要的，但它會請編譯器幫你檢查。少寫一個 `const` 就會變成另一個 function，沒有 `override` 的話編譯器不會報錯，只是行為默默不對：

```cpp
class Dog : public Animal {
    void speak() override;   // compile error：base 的版本有 const，signature 不同
};
```

`final` 則是禁止再被 override，或禁止 class 再被繼承。

## 2. Pure virtual function 與 abstract class

範例：[`02_abstract_class.cpp`](02_abstract_class.cpp)

```cpp
class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;   // pure virtual function
};
```

只要有一個 pure virtual function，這個 class 就是 **abstract class**，不能建立 object。Derived class 必須全部實作，否則自己也還是 abstract。

C++ 沒有 `interface` 關鍵字。只有 pure virtual function（加上 virtual destructor）的 class，作用就等同於 Java 的 interface。

```text
Circle area = 12.5664
Rectangle area = 12
total = 24.5664
```

## 3. Virtual function 怎麼運作？

多數編譯器用 **vtable** 實作：

```mermaid
flowchart LR
    subgraph obj["Circle object"]
        vptr
        r_
    end
    subgraph vt["Circle vtable"]
        a["area"]
        n["name"]
    end
    vptr --> vt
    a --> ca["Circle::area()"]
    n --> cn["Circle::name()"]
```

- 每個有 virtual function 的 **class** 有一張 vtable，記錄該呼叫哪個 function。
- 每個 **object** 多一個隱藏的 pointer（vptr），指向自己 class 的 vtable。
- 呼叫時先查表再跳過去，所以成本是每個 object 多一個 pointer 的空間，以及呼叫時多一次間接存取。

## 4. Object slicing

範例：[`03_slicing.cpp`](03_slicing.cpp)

把 `Dog` 用 pass by value 傳給 `Animal` 參數時，只有 `Animal` 的部分被複製，`Dog` 的部分被切掉：

```text
by value:     ...
by reference: Woof
by pointer:   Woof
```

`std::vector<Animal>` 也有同樣的問題，所以才要用 `std::vector<std::unique_ptr<Animal>>`。

## 5. Virtual destructor

範例：[`04_virtual_destructor.cpp`](04_virtual_destructor.cpp)

```cpp
Base* p = new Derived;
delete p;
```

如果 `~Base()` 不是 `virtual`，這是 **undefined behavior**，常見的結果是 `~Derived()` 沒有執行，造成 memory leak。加上 `virtual` 後兩個都會執行：

```text
  + Base
  + Derived (allocate)
  - Derived (free)
  - Base
```

**規則：只要 class 裡有任何 virtual function，destructor 就寫成 `virtual`。**

## 6. `dynamic_cast`

範例：[`05_dynamic_cast.cpp`](05_dynamic_cast.cpp)

從 base pointer 轉回 derived pointer 稱為 **downcast**。`dynamic_cast` 會在執行時檢查，型別不符就回傳 `nullptr`（用在 reference 上則是 throw `std::bad_cast`）。它相當於 Java 的 `instanceof` 加轉型。

```text
Woof
  (fetches the ball)
Meow
```

如果發現自己寫了一長串 `dynamic_cast` 來判斷型別，通常代表那段行為應該做成 virtual function。

## Overload、override、hide 比較

| | 位置 | 條件 |
|---|---|---|
| **Overload** | 同一個 class | 同名，參數不同 |
| **Override** | base 與 derived | base 有 `virtual`，signature 相同 |
| **Hide** | base 與 derived | 同名，但不符合 override 的條件 |

## 常見錯誤

| 錯誤 | 結果 |
|---|---|
| Base class 忘了寫 `virtual` | 永遠呼叫 base 的版本 |
| 在 constructor 或 destructor 裡呼叫 virtual function | 不會跑到 derived 的版本，因為那時 derived 的部分還沒建立或已經消失 |
| Override 時改了 default argument | default argument 看的是變數型別，會拿到 base 的值 |

## 練習

### 觀念題

這段程式想印出 `Meow`，結果印出 `...`。請找出所有問題。

```cpp
class Animal {
public:
    virtual void speak() const { std::cout << "...\n"; }
};

class Cat : public Animal {
public:
    void speak() { std::cout << "Meow\n"; }
};

void talk(Animal a) { a.speak(); }

int main() {
    Cat c;
    talk(c);
}
```

<details>
<summary>看答案</summary>

1. `Cat::speak()` 少了 `const`，所以它不是 override，而是另一個 function。只要寫 `override`，編譯器就會直接報錯。
2. `talk` 用 pass by value，發生 object slicing，應該改成 `const Animal&`。
3. `Animal` 沒有 virtual destructor。這段程式不會因此出錯，但之後用 `Animal*` 刪除 `Cat` 時就是 undefined behavior。

只修正其中一個，結果仍然是 `...`，前兩個必須一起改。

</details>

### 實作題

設計一個通知系統：

- Abstract class `Notifier`，有一個 pure virtual function `send(message)`
- `EmailNotifier`（儲存 email）和 `SmsNotifier`（儲存電話，只送出前 10 個字元）
- `sendAll(notifiers, message)`：把訊息送給所有 `Notifier`

完成後想一想：如果要新增 `PushNotifier`，`sendAll` 需要修改嗎？

用這段程式測試：

```cpp
int main() {
    std::vector<std::unique_ptr<Notifier>> notifiers;
    notifiers.push_back(std::make_unique<EmailNotifier>("amy@example.com"));
    notifiers.push_back(std::make_unique<SmsNotifier>("555-0100"));
    sendAll(notifiers, "Class starts at 9:00");
}
```

預期結果：

```text
[email to amy@example.com] Class starts at 9:00
[sms to 555-0100] Class star
```

參考解答：[`07_notifier.cpp`](../solutions/07_notifier.cpp)。做法不只一種，結果正確、data 有保護好就可以。

---

[上一章：Inheritance](../06-inheritance/README.md)｜[回目錄](../README.md)｜[下一章：Smart Pointer 與 Composition](../08-smart-pointer-composition/README.md)
