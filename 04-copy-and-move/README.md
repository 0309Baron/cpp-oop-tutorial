# Ch4 Copy 與 Move

這是整份教程最難、也最有 C++ 特色的一章，Java 和 Python 都沒有對應的東西。先記住結論：

> **平常寫 class 用 `std::vector`、`std::string`、smart pointer 存資料，這章的五個特殊 function 你一個都不用寫（Rule of Zero）。**

不過 Rule of Three 是考試和面試的常客，而且要懂它，才知道標準函式庫幫你做了什麼。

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

---

[上一章：Encapsulation](../03-encapsulation/README.md)｜[回目錄](../README.md)｜[下一章：Operator Overloading](../05-operator-overloading/README.md)
