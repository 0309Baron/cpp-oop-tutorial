# Ch1 Class 與 Object

**Class** 是設計圖，**object** 是照著設計圖做出來的實體。Class 把 data（**data member**）和操作 data 的 function（**member function**）放在一起。

**讀完這一章，你能夠：**

- 說明 class 和 object 的差別
- 用 `private` 和 `public` 保護 data
- 分辨複製 object、reference 和 pointer 的行為
- 把 class 拆成 header 和 source

## 1. 為什麼不用 struct 加一堆 function 就好？

範例：[`01_first_class.cpp`](01_first_class.cpp)

用 `struct` 時，data 全部公開，任何一行程式都能把餘額改成負的：

```cpp
RawAccount raw{"Amy", 100};
raw.balance = -99999;   // 編譯器不會阻止
```

改用 `class`，把 data 設成 `private`，外界只能透過你提供的 function 操作，檢查邏輯就只需要寫在一個地方：

```cpp
class BankAccount {
public:
    bool withdraw(int amount) {
        if (amount <= 0 || amount > balance_) return false;
        balance_ -= amount;
        return true;
    }
private:
    int balance_;
};   // 這個分號不能漏
```

執行結果：

```text
RawAccount balance: -99999
Bob: 150
withdraw(1000) rejected
Bob: 150
```

### Access specifier

| Specifier | class 自己 | derived class | 外部 |
|---|---|---|---|
| `public` | 可 | 可 | 可 |
| `protected` | 可 | 可 | 不可 |
| `private` | 可 | 不可 | 不可 |

`struct` 和 `class` 在 C++ 裡幾乎一樣，差別只有預設值：`struct` 的 member 和 inheritance 預設是 `public`，`class` 預設是 `private`。慣例上，純粹裝資料用 `struct`，有規則要維護用 `class`。

> `balance_` 結尾的底線只是命名習慣，用來區分 data member 和 parameter，沒有語法意義。

## 2. Value semantics：和 Java、Python 最大的不同

範例：[`02_value_semantics.cpp`](02_value_semantics.cpp)

在 Java 裡，`Counter b = a;` 之後 `a` 和 `b` 指向同一個 object。在 C++ 裡，同一行會**複製**出一個新的 object。

```cpp
Counter b = a;    // 複製，a 和 b 互不影響
Counter& r = a;   // reference，r 是 a 的別名
Counter* p = &a;  // pointer，p 存 a 的 address
```

```mermaid
flowchart LR
    subgraph java["Java"]
        ja[a] --> jo((object))
        jb[b] --> jo
    end
    subgraph cpp["C++"]
        ca["a（object 本身）"]
        cb["b（另一個 object）"]
    end
```

執行結果：

```text
copy:      a=1 b=2
reference: a=2 r=2
after byValue:     2
after byReference: 3
after byPointer:   4
```

傳參數時怎麼選：

| 寫法 | 使用時機 |
|---|---|
| `const T&` | 只讀取，而且 `T` 不是很小的型別。**最常用** |
| `T&` | 要修改呼叫端的 object |
| `T` | `int`、`double` 這類小型別，或本來就需要一份副本 |
| `T*` | 可能是 `nullptr`（代表「沒有」）時 |

存取 member 時，object 和 reference 用 `.`，pointer 用 `->`。`p->f()` 等於 `(*p).f()`。

## 3. `this` pointer

範例：[`03_this_pointer.cpp`](03_this_pointer.cpp)

每個（非 `static`）member function 裡都有一個 `this`，指向呼叫它的 object。它是 pointer，所以用 `this->width`，不是 Java 的 `this.width`。

常見用途有兩個：parameter 和 member 同名時用來區分，以及回傳 `*this` 做 method chaining。

```text
area = 12
box vs box:  true
box vs copy: false
```

## 4. 拆成 header 和 source

範例：[`split/`](split)

程式變大後，慣例是把 class 拆成兩個檔案：

- `BankAccount.h`：**declaration**，說明這個 class 有什麼
- `BankAccount.cpp`：**definition**，寫每個 function 怎麼做

其他檔案只要 `#include "BankAccount.h"` 就能使用。編譯時要把所有 `.cpp` 一起給編譯器：

```bash
cd split
g++ -std=c++17 main.cpp BankAccount.cpp -o app
```

## 常見錯誤

| 錯誤 | 結果 |
|---|---|
| class 結尾忘記 `;` | compile error。新版 g++ 會直接說 `expected ';' after class definition`，有些編譯器則會指向後面的程式碼 |
| 編譯時漏掉 `BankAccount.cpp` | `undefined reference to ...`，這是 linker error，不是語法錯誤 |
| `Counter c = new Counter();`（Java 寫法） | compile error。直接寫 `Counter c;` 就好 |
| `Counter c();` | 這會被當成 **function declaration**，不是建立 object。要寫 `Counter c;` 或 `Counter c{};` |

## 練習

### 觀念題

下面的程式會印出什麼？先寫下答案，再編譯驗證。

```cpp
class Counter {
public:
    void add() { ++n_; }
    int get() const { return n_; }
private:
    int n_ = 0;
};

void twice(Counter c) { c.add(); c.add(); }

int main() {
    Counter a;
    Counter b = a;
    Counter& r = a;
    r.add();
    twice(a);
    b.add();
    b.add();
    std::cout << a.get() << " " << b.get() << " " << r.get() << "\n";
}
```

<details>
<summary>看答案</summary>

```text
1 2 1
```

`r` 是 `a` 的別名，所以 `r.add()` 改到 `a`。`twice` 用 pass by value，改的是副本。`b` 是獨立的 object，只被自己的 `add()` 影響。

</details>

### 實作題

寫一個 `WaterBottle` class，建立時指定容量（ml），一開始是空的：

- `fill(ml)`：加水，超過容量的部分會溢出
- `drink(ml)`：喝水，回傳**實際**喝到的量（剩下的可能不夠）
- `amount()`：目前的水量
- 外界不能直接修改水量

用這段程式測試：

```cpp
int main() {
    WaterBottle bottle(500);
    bottle.fill(300);
    bottle.fill(400);
    std::cout << "amount: " << bottle.amount() << "\n";
    std::cout << "drank:  " << bottle.drink(200) << "\n";
    std::cout << "drank:  " << bottle.drink(1000) << "\n";
    std::cout << "amount: " << bottle.amount() << "\n";
}
```

預期結果：

```text
amount: 500
drank:  200
drank:  300
amount: 0
```

參考解答：[`01_water_bottle.cpp`](../solutions/01_water_bottle.cpp)。做法不只一種，結果正確、data 有保護好就可以。

---

[回目錄](../README.md)｜[下一章：Constructor 與 Destructor](../02-constructor-destructor/README.md)
