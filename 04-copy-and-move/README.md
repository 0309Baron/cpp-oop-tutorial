# Ch4 Copy 與 Move

這一章處理 C++ 特有的問題：object 被複製時，它擁有的資源該怎麼辦？內容是整份教材最難的，先看結論：

> **平常寫 class 用 `std::vector`、`std::string`、smart pointer 存資料，這章的五個特殊 function 你一個都不用寫（Rule of Zero）。**

那為什麼還要學？因為自己寫過一次，才會明白標準函式庫幫你處理了什麼，也才看得懂直接管理 memory 的程式碼。

**讀完這一章，你能夠：**

- 解釋 shallow copy 為什麼會出問題
- 寫出正確的 copy constructor 和 copy assignment
- 說明 move 和 copy 的差別
- 知道什麼時候一個都不用寫（Rule of Zero）

## 1. Shallow copy 的問題

範例：[`01_shallow_copy.cpp`](01_shallow_copy.cpp)

Object 被複製時，編譯器自動產生的 copy 會逐一複製每個 member。Member 是 raw pointer 時，複製到的只是 **address**：

```mermaid
flowchart LR
    subgraph shallow["Shallow copy"]
        a1["a.data_"] --> m1[("同一塊 memory")]
        b1["b.data_"] --> m1
    end
    subgraph deep["Deep copy"]
        a2["a.data_"] --> m2[("memory 1")]
        b2["b.data_"] --> m3[("memory 2")]
    end
```

後果有兩個：改 `b` 會影響 `a`，而且兩個 destructor 會把同一塊 memory `delete` 兩次（**double free**，undefined behavior）。

```text
a[0] = 999  (changed through b!)
b[0] = 999
```

## 2. Rule of Three

範例：[`02_rule_of_three.cpp`](02_rule_of_three.cpp)

如果你需要自己寫下面**任何一個**，通常三個都要寫：

1. **Destructor**：`~IntArray()`
2. **Copy constructor**：`IntArray(const IntArray& other)`
3. **Copy assignment operator**：`IntArray& operator=(const IntArray& other)`

後兩個怎麼分？看左邊的 object 是不是剛誕生：

```cpp
IntArray b = a;   // b 剛誕生  → copy constructor（雖然有等號）
c = a;            // c 早就存在 → copy assignment
```

Copy assignment 多了三件事要處理：

```cpp
IntArray& operator=(const IntArray& other) {
    if (this != &other) {                      // (1) 防止 a = a 時先刪掉自己的資料
        int* newData = new int[other.size_];   // 先配置新的，失敗時舊資料還在
        std::copy(other.data_, other.data_ + other.size_, newData);
        delete[] data_;                        // (2) 釋放舊資源
        data_ = newData;
        size_ = other.size_;
    }
    return *this;                              // (3) 回傳自己，才能寫 a = b = c
}
```

```text
IntArray b = a;
  copy constructor
c = a;
  copy assignment
a[0]=10 b[0]=999 c[0]=10
```

> Copy constructor 的參數一定要是 reference。如果 pass by value，傳參數本身就需要複製，會無限遞迴，所以編譯器直接禁止。

## 3. Move semantics 與 Rule of Five

範例：[`03_move.cpp`](03_move.cpp)

有時候來源馬上就不需要了，複製一百萬個 `int` 再把原本的丟掉很浪費。**Move** 的做法是直接接手對方的 pointer：

```cpp
IntArray(IntArray&& other) noexcept
    : size_(std::exchange(other.size_, 0)),          // 拿走 size，對方設成 0
      data_(std::exchange(other.data_, nullptr)) {}  // 拿走 pointer，對方設成 nullptr
```

- `IntArray&&` 是 **rvalue reference**，可以接「暫時的 object」或被 `std::move` 標記的 object。
- `std::move(a)` 本身**不會搬任何東西**，它只是告訴編譯器「`a` 可以被搬走」。
- `std::exchange(x, v)` 把 `x` 設成 `v`，並回傳 `x` 原本的值。
- 對方一定要設成 `nullptr`，否則它的 destructor 會把你剛接手的 memory 釋放掉。
- 加 `noexcept`，`std::vector` 擴充容量時才會放心用 move，否則會退回 copy。

Rule of Three 加上 move constructor 和 move assignment operator，就是 **Rule of Five**。

```text
IntArray b = a;
  copy constructor: allocate 1000000 ints
IntArray c = std::move(a);
  move constructor: no allocation
  a.size()=0 c.size()=1000000
b = IntArray(5);
  move assignment: no allocation
  b.size()=5
```

被 move 之後的 `a` 還是合法的 object，可以重新賦值，但不要再依賴它的內容。

## 4. Rule of Zero：實際上該這樣寫

範例：[`04_rule_of_zero.cpp`](04_rule_of_zero.cpp)

把 `int*` 換成 `std::vector<int>`，它自己就有正確的 copy、move 和 destructor，你的 class 自動跟著正確：

```cpp
class IntArray {
    std::vector<int> data_;   // 五個特殊 function 都不用寫
};
```

```text
a[0]=10 b[0]=999
c[0]=999 c.size()=3
```

## 5. 禁止複製

有些東西本來就不該被複製，例如 connection 或 lock，用 `= delete`：

```cpp
Connection(const Connection&) = delete;
Connection& operator=(const Connection&) = delete;
```

## 整理

| 情況 | 該怎麼做 |
|---|---|
| Member 都是 `int`、`string`、`vector`、smart pointer | **Rule of Zero**，什麼都不寫 |
| 必須自己管理 raw resource | **Rule of Five**，全部都寫 |
| 這個 object 不該被複製 | copy 的兩個 function 設為 `= delete` |

## 練習

### 觀念題

假設 `Data` 的五個特殊 function 都有寫，標示的四行分別呼叫哪一個？

```cpp
Data a;
Data b = a;               // (1)
Data c = std::move(a);    // (2)
b = c;                    // (3)
b = std::move(c);         // (4)
```

<details>
<summary>看答案</summary>

1. Copy constructor：`b` 剛誕生
2. Move constructor：`c` 剛誕生，而且來源用 `std::move` 標記
3. Copy assignment：`b` 早就存在
4. Move assignment：`b` 早就存在，而且來源用 `std::move` 標記

判斷方法：先看左邊是不是剛誕生（constructor 或 assignment），再看右邊能不能搬走（move 或 copy）。

</details>

### 實作題

寫一個 `Text` class，用 `char*` 儲存自己的一份字串：

1. 完成 destructor、copy constructor、copy assignment（Rule of Three）
2. 提供 `setFirst(char c)` 修改第一個字元，`get()` 取得內容
3. 確認修改副本不會影響原本的 object
4. 再寫一個 `SimpleText`，改用 `std::string` 儲存，比較兩者的程式碼長度

測試程式裡的 `test<T>()` 是 function template，Ch9 會介紹。現在只要知道它讓兩個 class 共用同一段測試。

用這段程式測試：

```cpp
// 兩個 class 的 interface 相同，可以用同一段程式測試（template 在 Ch9 介紹）
template <typename T>
void test() {
    T a("cat");
    T b = a;  // copy constructor
    b.setFirst('b');
    T c("");
    c = a;  // copy assignment
    c.setFirst('h');
    std::cout << a.get() << " " << b.get() << " " << c.get() << "\n";
}

int main() {
    test<Text>();
    test<SimpleText>();
}
```

預期結果：

```text
cat bat hat
cat bat hat
```

參考解答：[`04_text.cpp`](../solutions/04_text.cpp)。做法不只一種，結果正確、data 有保護好就可以。

---

[上一章：Encapsulation](../03-encapsulation/README.md)｜[回目錄](../README.md)｜[下一章：Operator Overloading](../05-operator-overloading/README.md)
