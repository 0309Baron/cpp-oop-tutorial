# Ch8 Smart Pointer 與 Composition

上一章的 polymorphism 需要用 pointer 存 object，那誰負責 `delete`？**Smart pointer** 用 RAII 解決這個問題：pointer 消失時自動釋放 object。

以下都在 `<memory>` 裡。

**讀完這一章，你能夠：**

- 依照 ownership 選擇適合的 smart pointer
- 用 `std::move` 轉移 `unique_ptr`
- 用 composition 取代不必要的 inheritance

## 1. `std::unique_ptr`

範例：[`01_unique_ptr.cpp`](01_unique_ptr.cpp)

一個 object 只有**一個** owner。不能複製，只能用 `std::move` 轉移。

```cpp
auto a = std::make_unique<Report>("A");   // 取代 new
archive(std::move(a));                    // ownership 轉移，a 變成 null
```

```text
  + A
  + B
  reading A
  archiving A
  - A
a is null after move
leaving main
  - B
```

它在一般情況下和 raw pointer 一樣大、一樣快，所以**預設就用它**。

## 2. `std::shared_ptr` 與 `std::weak_ptr`

範例：[`02_shared_weak_ptr.cpp`](02_shared_weak_ptr.cpp)

`shared_ptr` 允許多個 owner，內部有一個 **reference count**，歸零時才 `delete`，概念和 Python 的 reference counting 很像。

但如果兩個 object 互相用 `shared_ptr` 指著對方，count 永遠不會歸零，就會 leak。這叫 **reference cycle**，解法是其中一邊改用 `weak_ptr`：

```mermaid
flowchart LR
    Team -- shared_ptr --> Player
    Player -. weak_ptr .-> Team
```

`weak_ptr` 不能直接使用，要先呼叫 `lock()` 確認 object 還在。

```text
amy use_count  = 2
team use_count = 1
Amy plays for Tigers
leaving block
  - Team Tigers
Amy has no team
leaving main
  - Player Amy
```

`amy` 的 count 是 2（`main` 和 `Team` 各一），`team` 的 count 是 1，因為 `Player` 用的是 `weak_ptr`。

### 怎麼選？

| 情況 | 用什麼 |
|---|---|
| 不需要 polymorphism，也不需要延長壽命 | 直接放 stack，不用 pointer |
| 需要 heap object | `unique_ptr` |
| 真的有多個 owner，說不準誰最後離開 | `shared_ptr` |
| 只想觀察 `shared_ptr` 管理的 object | `weak_ptr` |
| 只是使用，不擁有 | `T&`，或可能為空時用 `T*` |

## 3. Composition over inheritance

範例：[`03_strategy.cpp`](03_strategy.cpp)

- **Inheritance** 是 is-a：Circle is a Shape
- **Composition** 是 has-a：Cart has a DiscountPolicy

假設購物車有不同折扣。用 inheritance 會做出 `StudentCart`、`VipCart`，如果再加上不同的運費規則，就會變成 `VipFreeShippingCart` 這種組合爆炸。用 composition，每種會變的行為各自是一個 member：

```mermaid
classDiagram
    class Cart {
        -double total_
        +checkout() double
    }
    class DiscountPolicy {
        <<abstract>>
        +apply(price) double
    }
    Cart *-- DiscountPolicy
    DiscountPolicy <|-- NoDiscount
    DiscountPolicy <|-- PercentOff
```

這個設計叫 **Strategy pattern**，還有一個好處是可以在執行時替換行為：

```text
normal:  150
20% off: 120
```

## 常見錯誤

| 錯誤 | 結果 |
|---|---|
| 用同一個 raw pointer 建立兩個 smart pointer | double free |
| `std::move` 之後繼續使用原本的 `unique_ptr` | 它已經是 null，dereference 是 undefined behavior |
| 對 `p.get()` 的結果呼叫 `delete` | double free |
| 到處都用 `shared_ptr` | ownership 變得不清楚，也有額外成本 |

## 練習

### 觀念題

下列情況各該用什麼？從 `unique_ptr`、`shared_ptr`、`weak_ptr`、reference 中選擇。

1. 一個 `Game` 擁有許多 `Enemy`，`Game` 結束時全部消失
2. 一個 function 只需要讀取 `Enemy` 的血量
3. 同一張圖片被多個 `Enemy` 共用，沒人用時才釋放
4. `Enemy` 要記住目前追蹤的 `Player`，但 `Player` 可能先離開（`Player` 由 `shared_ptr` 管理）

<details>
<summary>看答案</summary>

1. `unique_ptr`：擁有者只有 `Game`，例如 `std::vector<std::unique_ptr<Enemy>>`
2. `const Enemy&`：只是使用，和 ownership 無關
3. `shared_ptr`：真的有多個擁有者
4. `weak_ptr`：只觀察，不影響 `Player` 的壽命，使用前用 `lock()` 確認還在

</details>

### 實作題

寫一個可以替換輸出格式的 `Logger`：

- Abstract class `Formatter`，有 `format(message)`
- `PlainFormatter`：原樣輸出
- `TagFormatter`：在前面加上標籤，例如 `[WARN] disk almost full`
- `Logger` 擁有一個 `Formatter`，可以用 `setFormatter` 替換

用這段程式測試：

```cpp
int main() {
    Logger logger(std::make_unique<PlainFormatter>());
    logger.log("server started");
    logger.setFormatter(std::make_unique<TagFormatter>("WARN"));
    logger.log("disk almost full");
}
```

預期結果：

```text
server started
[WARN] disk almost full
```

參考解答：[`08_logger.cpp`](../solutions/08_logger.cpp)。做法不只一種，結果正確、data 有保護好就可以。

---

[上一章：Polymorphism](../07-polymorphism/README.md)｜[回目錄](../README.md)｜[下一章：Class Template](../09-class-template/README.md)
