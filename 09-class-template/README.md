# Ch9 Class Template

**Class template** 讓你把型別當成參數。你每天用的 `std::vector<int>` 就是一個 class template。

## 1. 寫一個 `Stack<T>`

範例：[`01_stack.cpp`](01_stack.cpp)

```cpp
template <typename T>
class Stack {
public:
    void push(const T& value) { data_.push_back(value); }
private:
    std::vector<T> data_;
};

Stack<int> numbers;
Stack<std::string> words;
```

編譯器看到 `Stack<int>` 和 `Stack<std::string>` 時，會各產生一份程式碼，這個過程叫 **instantiation**。

```text
size = 3
3 2 1 
hello
error: stack is empty
```

> **Template 的實作要放在 header。** 編譯器產生程式碼時必須看得到完整內容，把實作放進另一個 `.cpp`，通常會得到 `undefined reference` 的 linker error。

### 和 Java Generics 的差別

| | C++ template | Java generics |
|---|---|---|
| 做法 | 每種型別各產生一份程式碼 | **Type erasure**，執行時共用一份 |
| 可以用 `int` 嗎 | 可以 | 不行，要用 `Integer` |
| 型別不合時 | 用到該功能時才報錯，訊息通常很長 | 依照 `extends` 限制檢查 |

## 2. Static polymorphism

範例：[`02_static_polymorphism.cpp`](02_static_polymorphism.cpp)

`Duck` 和 `Robot` 沒有共同的 base class，但只要有 `speak()` 就能傳進同一個 function template：

```text
Quack
Beep
```

| | Virtual function | Template |
|---|---|---|
| 決定時機 | 執行時（**dynamic polymorphism**） | 編譯時（**static polymorphism**） |
| 需要共同 base class | 需要 | 不需要 |
| 能把不同型別放進同一個 `vector` | 可以（存 base pointer） | 不行 |
| 執行成本 | 查 vtable | 無 |

選擇原則：型別要到執行時才知道，或需要混在同一個 container，用 virtual function。編譯時就知道型別，用 template。

---

[上一章：Smart Pointer 與 Composition](../08-smart-pointer-composition/README.md)｜[回目錄](../README.md)｜[下一章：Final Project](../10-final-project/README.md)
