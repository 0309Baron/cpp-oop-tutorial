# Ch3 Encapsulation

**Encapsulation** 是把 data 和規則包在一起，外界只能透過你定義的 interface 操作。重點不是「幫每個 member 寫 getter 和 setter」，而是**保護 invariant**，也就是 object 任何時候都必須成立的條件。

**讀完這一章，你能夠：**

- 找出 class 的 invariant，並用 private data 加檢查來保護
- 正確使用 const member function
- 判斷什麼時候適合用 `static` 和 `friend`

## 1. 保護 invariant

範例：[`01_invariant.cpp`](01_invariant.cpp)

「股價必須大於 0」就是一個 invariant。只要所有修改都經過 `setPrice`，這個條件就不可能被破壞：

```cpp
void setPrice(double price) {
    if (price <= 0) {
        throw std::invalid_argument("price must be positive");
    }
    price_ = price;
}
```

Constructor 也呼叫 `setPrice`，所以不合理的 `Stock` 根本建立不出來。`symbol_` 沒有 setter，因為它建立後就不該改變。

```text
ABC 105.5
error: price must be positive
price is still 105.5
cannot construct: price must be positive
```

設計時先問「外界需要對它**做什麼**」，而不是「它有哪些 data」。`account.withdraw(100)` 比 `account.setBalance(account.getBalance() - 100)` 好，因為檢查邏輯留在 class 裡面。

## 2. Const correctness

範例：[`02_const_correctness.cpp`](02_const_correctness.cpp)

在 member function 後面加 `const`，代表承諾不修改 object：

```cpp
std::size_t size() const { return songs_.size(); }   // 只讀取，加 const
void add(const std::string& song);                   // 會修改，不加
```

這會影響誰能呼叫它：

| | const member function | 非 const member function |
|---|---|---|
| 一般 object | 可呼叫 | 可呼叫 |
| `const` object 或 `const T&` | 可呼叫 | **compile error** |

因為參數常寫成 `const T&`，所以只要忘了在 getter 後面加 `const`，別人就沒辦法用。原則是：**不修改 object 的 function 一律加 `const`**。

```text
0: Song A
1: Song C
```

> 不要和 `const int f()` 搞混。寫在前面的 `const` 修飾 return type，寫在後面的才是 const member function。

## 3. `static` member

範例：[`03_static_and_friend.cpp`](03_static_and_friend.cpp)

`static` data member 全 class 共用一份，用 `ClassName::` 存取，不需要 object：

```cpp
class Order {
public:
    static int totalCreated() { return nextId_ - 1; }
private:
    inline static int nextId_ = 1;
};

Order::totalCreated();
```

C++17 之前沒有 `inline static`，必須在 `.cpp` 檔另外寫一行 `int Order::nextId_ = 1;`。舊的程式碼裡很常見。

## 4. `friend`

`friend` 讓指定的 function 或 class 存取自己的 `private`。最常見的正當用途是 overload `operator<<`（[Ch5](../05-operator-overloading/README.md)）。

它是單向的，不會繼承，也不會傳遞：A 把 B 當 friend，不代表 B 也把 A 當 friend。用太多通常表示 class 切得不好。

```text
created: 0
#1 coffee
#2 bagel
created: 2
```

## 常見錯誤

| 錯誤 | 說明 |
|---|---|
| getter 忘了加 `const` | 傳成 `const T&` 後就不能呼叫 |
| getter 回傳非 const reference，例如 `int& balance()` | 外界可以寫 `acc.balance() = -1;`，等於把 `private` 打開 |
| 在 static function 裡用非 static member | compile error，因為沒有 `this` |

## 練習

### 觀念題

這個 class 有兩個設計問題，請找出來。

```cpp
class Thermometer {
public:
    double& celsius() { return celsius_; }
    void set(double c) {
        if (c >= -273.15) celsius_ = c;
    }
private:
    double celsius_ = 0;
};
```

<details>
<summary>看答案</summary>

1. `celsius()` 回傳非 const reference，外界可以寫 `t.celsius() = -999;`，完全繞過 `set` 的檢查。
2. `celsius()` 沒有加 `const`，收到 `const Thermometer&` 的 function 不能讀取溫度。

改成 `double celsius() const { return celsius_; }` 就能同時解決。

另外可以討論：`set` 收到不合理的值時安靜地忽略，呼叫的人不會知道失敗了，改成 throw exception 會不會更好？

</details>

### 實作題

寫一個 `GradeBook` class，記錄一門課的成績：

- `add(score)`：分數必須在 0 到 100 之間，否則 throw `std::invalid_argument`
- `average()`：回傳平均，沒有任何成績時 throw `std::logic_error`
- `course()`：課程名稱
- `GradeBook::count()`：總共建立過幾本

並寫一個 `void report(const GradeBook& book)` 印出課程和平均。

用這段程式測試：

```cpp
int main() {
    GradeBook math("Math");
    GradeBook art("Art");
    math.add(80);
    math.add(95);
    report(math);

    try {
        math.add(120);
    } catch (const std::invalid_argument& e) {
        std::cout << "error: " << e.what() << "\n";
    }
    try {
        report(art);
    } catch (const std::logic_error& e) {
        std::cout << "error: " << e.what() << "\n";
    }
    std::cout << "books: " << GradeBook::count() << "\n";
}
```

預期結果：

```text
Math: 87.5
error: score must be 0-100
error: no scores yet
books: 2
```

參考解答：[`03_grade_book.cpp`](../solutions/03_grade_book.cpp)。做法不只一種，結果正確、data 有保護好就可以。

---

[上一章：Constructor 與 Destructor](../02-constructor-destructor/README.md)｜[回目錄](../README.md)｜[下一章：Copy 與 Move](../04-copy-and-move/README.md)
