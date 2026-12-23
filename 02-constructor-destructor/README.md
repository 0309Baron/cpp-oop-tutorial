# Ch2 Constructor 與 Destructor

**Constructor** 在 object 誕生時自動執行，負責讓 object 一出生就處於合理狀態。**Destructor** 在 object 消失時自動執行，負責善後。

**讀完這一章，你能夠：**

- 寫出 constructor，並使用 member initializer list
- 說出 object 何時建立、何時消失
- 用 RAII 管理需要釋放的資源

## 1. Constructor

範例：[`01_constructors.cpp`](01_constructors.cpp)

Constructor 和 class 同名，沒有 return type，可以 overload：

```cpp
class Student {
public:
    Student() : Student("Unknown", 0) {}          // default constructor
    Student(const std::string& name, int score)   // parameterized constructor
        : name_(name), score_(score) {}           // member initializer list
private:
    std::string name_;
    int score_;
};
```

第一個 constructor 直接呼叫第二個，這叫 **delegating constructor**，相當於 Java 的 `this("Unknown", 0)`。

如果你一個 constructor 都沒寫，編譯器會送你一個 default constructor。只要你寫了任何一個，編譯器就不再送，需要時可以用 `Student() = default;` 要回來。

### 為什麼用 member initializer list？

```cpp
// 不建議：name_ 先被 default construct 成空字串，再被 assign 一次
Student(const std::string& name) { name_ = name; }

// 建議：name_ 直接用 name 建立
Student(const std::string& name) : name_(name) {}
```

除了效率，有些 member **只能**用 initializer list 設定：`const` member、reference member，以及沒有 default constructor 的 member。

> **順序陷阱**：member 的初始化順序是「在 class 裡宣告的順序」，和 initializer list 寫的順序無關。讓兩者保持一致，就不會踩到。

### `explicit`

只有一個參數的 constructor，預設會被編譯器拿來做 **implicit conversion**：

```cpp
class Meter {
public:
    explicit Meter(int value);
};
void printLength(const Meter& m);

printLength(5);         // 有 explicit：compile error。沒有的話會偷偷變成 Meter(5)
printLength(Meter(5));  // OK
```

單一參數的 constructor 習慣上都加 `explicit`，除非你真的想要這種轉換。

執行結果：

```text
Unknown (0)
Amy (95)
Bob (88)
full mark 100, top: Amy (95)
5 m
```

## 2. Destructor 與 object lifetime

範例：[`02_lifetime.cpp`](02_lifetime.cpp)

Destructor 的名字是 `~ClassName`，沒有參數，也不能 overload。

C++ 沒有 garbage collector，但 object 消失的時間點是**完全確定**的：

| 建立方式 | 位置 | 何時消失 |
|---|---|---|
| `Tracer a("a");` | stack | 離開 `{ }` 時自動消失 |
| `new Tracer("x")` | heap | 直到你 `delete` 它 |

同一個 scope 裡，**後建立的先消失**。

```text
enter main
  + a
enter block
  + b
  + c
leaving block
  - c
  - b
heap object
  + heap
  - heap
leaving main
  - a
```

## 3. RAII

範例：[`03_raii.cpp`](03_raii.cpp)

既然 destructor 一定會執行，就可以把「釋放資源」寫在裡面。這個手法叫 **RAII**（Resource Acquisition Is Initialization）：

- constructor 取得資源（memory、file、lock、connection）
- destructor 釋放資源

這樣不管 function 是正常結束、提早 `return`，還是 throw exception，資源都會被釋放。作用類似 Java 的 try-with-resources 或 Python 的 `with`，但不用在每個使用的地方特別寫。

```text
job(42)
  open connection
  send 42
  close connection
job(0)
  open connection
  nothing to do
  close connection
job(-1)
  open connection
  close connection
  caught: negative data
```

標準函式庫到處都是 RAII：`std::string`、`std::vector`、`std::ofstream` 都是靠 destructor 自動清理。

## 常見錯誤

| 錯誤 | 結果 |
|---|---|
| `new` 之後忘了 `delete` | **memory leak** |
| 同一個 pointer `delete` 兩次 | **undefined behavior**，通常會 crash |
| `new int[10]` 卻用 `delete p;` | undefined behavior，array 要用 `delete[] p;` |
| `int score_;` 沒有初始化就讀取 | 讀到不確定的值。C++ 不像 Java 會自動補 0，建議寫 `int score_ = 0;` |

實務上請盡量少寫 `new` 和 `delete`，優先用 stack object、`std::vector` 和 smart pointer（[Ch8](../08-smart-pointer-composition/README.md)）。

## 練習

### 觀念題

下面的程式會印出什麼？

```cpp
class Noisy {
public:
    explicit Noisy(char c) : c_(c) { std::cout << c_; }
    ~Noisy() { std::cout << static_cast<char>(c_ - 'a' + 'A'); }
private:
    char c_;
};

int main() {
    Noisy a('a');
    {
        Noisy b('b');
        Noisy c('c');
    }
    Noisy d('d');
}
```

<details>
<summary>看答案</summary>

```text
abcCBdDA
```

小寫是建立，大寫是消失。離開內層 `{ }` 時，`c` 比 `b` 晚建立，所以先消失。`main` 結束時同理，先 `d` 後 `a`。

</details>

### 實作題

輸出 HTML 時很容易忘記關閉 tag。寫一個 `HtmlTag` class，用 RAII 保證一定會關閉：建立時印出 `<name>`，消失時印出 `</name>`。

想一想：這個 class 應該允許複製嗎？

用這段程式測試：

```cpp
int main() {
    HtmlTag list("ul");
    {
        HtmlTag item("li");
        std::cout << "Coffee\n";
    }
    {
        HtmlTag item("li");
        std::cout << "Tea\n";
    }
}
```

預期結果：

```text
<ul>
<li>
Coffee
</li>
<li>
Tea
</li>
</ul>
```

參考解答：[`02_html_tag.cpp`](../solutions/02_html_tag.cpp)。做法不只一種，結果正確、data 有保護好就可以。

---

[上一章：Class 與 Object](../01-class-and-object/README.md)｜[回目錄](../README.md)｜[下一章：Encapsulation](../03-encapsulation/README.md)
