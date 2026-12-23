# Ch10 Final Project：投資組合系統

把前面九章的觀念放進一個完整的小程式：一個 `Portfolio` 裡有現金、股票、債券，可以計算總市值、年收入和管理費。

## 設計

```mermaid
classDiagram
    class Asset {
        <<abstract>>
        -string name_
        +type() string
        +marketValue() double
        +yearlyIncome() double
    }
    class FeePolicy {
        <<abstract>>
        +fee(totalValue) double
    }
    class Portfolio {
        -string owner_
        +add(asset)
        +remove(name) bool
        +find(name) Asset
        +totalValue() double
        +yearlyFee() double
    }
    Asset <|-- Cash
    Asset <|-- Stock
    Asset <|-- Bond
    FeePolicy <|-- FlatFee
    FeePolicy <|-- PercentFee
    Portfolio *-- "many" Asset
    Portfolio *-- "1" FeePolicy
```

## 檔案

| 檔案 | 內容 |
|---|---|
| [`Asset.h`](Asset.h)、[`Asset.cpp`](Asset.cpp) | abstract class `Asset`，以及 `Cash`、`Stock`、`Bond` |
| [`FeePolicy.h`](FeePolicy.h) | 兩種管理費算法 |
| [`Portfolio.h`](Portfolio.h)、[`Portfolio.cpp`](Portfolio.cpp) | 擁有並管理所有 `Asset` |
| [`main.cpp`](main.cpp) | 示範 |

## 編譯與執行

```bash
g++ -std=c++17 main.cpp Asset.cpp Portfolio.cpp -o portfolio
./portfolio
```

```text
Portfolio of Amy
  Cash   Cash           5000.00      0.00
  Stock  ABC            5000.00    200.00
  Bond   GOV10Y        10000.00    300.00
  value 20000.00, income 500.00, fee 100.00

ABC rises to 80, switch to 1% fee (minimum 50)
Portfolio of Amy
  Cash   Cash           5000.00      0.00
  Stock  ABC            8000.00    200.00
  Bond   GOV10Y        10000.00    300.00
  value 23000.00, income 500.00, fee 230.00

remove GOV10Y
Portfolio of Amy
  Cash   Cash           5000.00      0.00
  Stock  ABC            8000.00    200.00
  value 13000.00, income 200.00, fee 130.00

error: price must be positive
error: duplicate asset: Cash
```

`Asset` 每一列依序是類型、名稱、市值、年收入。

## 用到了哪些觀念

| 觀念 | 出現的地方 |
|---|---|
| Header 與 source 分離（Ch1） | `Asset.h` / `Asset.cpp` |
| Constructor 檢查、initializer list（Ch2、Ch3） | `requirePositive(price, "price")` |
| Const correctness（Ch3） | 所有計算用的 function 都是 `const` |
| Rule of Zero（Ch4） | `Portfolio` 沒有寫 destructor |
| Operator overloading（Ch5） | `operator<<` 支援 `Asset` 和 `Portfolio` |
| Inheritance、abstract class（Ch6、Ch7） | `Asset` 和它的三個 derived class |
| Polymorphism（Ch7） | `totalValue()` 的迴圈 |
| `dynamic_cast`（Ch7） | `main.cpp` 修改股價 |
| `unique_ptr` 與 ownership（Ch8） | `add()` 接手 ownership，`find()` 只借出 |
| Composition、Strategy pattern（Ch8） | `Portfolio` 有一個 `FeePolicy` |

## 幾個設計決定

**為什麼 `add` 收 `std::unique_ptr<Asset>`？** 呼叫端必須寫 `std::move` 或直接傳暫時的 object，看程式碼就知道 ownership 交出去了。

**為什麼 `find` 回傳 raw pointer？** 在現代 C++ 裡，raw pointer 的慣例是「我不擁有它」。找不到時還能回傳 `nullptr`，reference 做不到。

**新增一種 `Fund` 要改哪裡？** 只要寫一個繼承 `Asset` 的 class，`Portfolio` 一行都不用動。這就是 **Open/Closed Principle**：對擴充開放，對修改封閉。

> 這是教學用的簡化模型。真實系統通常不會用 `double` 存金額，因為有 rounding error，而債券市值也會隨利率變動。

---

[上一章：Class Template](../09-class-template/README.md)｜[回目錄](../README.md)｜[Cheatsheet](../CHEATSHEET.md)
