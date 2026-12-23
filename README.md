# C++ OOP 教程

從 class 到 polymorphism，用可以直接執行的範例學 C++ 物件導向。

說明用中文，專有名詞保留英文，方便銜接英文課本和考試。

## 適合誰

已經會 C++ 的基本語法：變數、迴圈、function、`string`、array、pointer。

學過 Java 或 Python 會更輕鬆，教程隨時會對照，特別標出「看起來一樣，其實不同」的地方。

## 目錄

| 章節 | 內容 |
|---|---|
| [Ch1 Class 與 Object](01-class-and-object/README.md) | access specifier、value semantics、`this`、header 與 source |
| [Ch2 Constructor 與 Destructor](02-constructor-destructor/README.md) | initializer list、`explicit`、object lifetime、RAII |
| [Ch3 Encapsulation](03-encapsulation/README.md) | invariant、const correctness、`static`、`friend` |
| [Ch4 Copy 與 Move](04-copy-and-move/README.md) | shallow / deep copy、Rule of Three / Five / Zero |
| [Ch5 Operator Overloading](05-operator-overloading/README.md) | `+`、`==`、`<<`、`[]`、`++`、functor |
| [Ch6 Inheritance](06-inheritance/README.md) | base / derived、name hiding、diamond problem |
| [Ch7 Polymorphism](07-polymorphism/README.md) | `virtual`、`override`、abstract class、vtable、slicing |
| [Ch8 Smart Pointer 與 Composition](08-smart-pointer-composition/README.md) | `unique_ptr`、`shared_ptr`、`weak_ptr`、Strategy pattern |
| [Ch9 Class Template](09-class-template/README.md) | `Stack<T>`、static polymorphism |
| [Ch10 Final Project](10-final-project/README.md) | 投資組合系統，整合所有觀念 |
| [Cheatsheet](CHEATSHEET.md) | 語法範本、C++ / Java / Python 對照、常見錯誤訊息 |

建議照順序讀。時間不夠的話，先讀 Ch1、Ch2、Ch3、Ch6、Ch7，這是 OOP 的主幹。Ch4 最難，第一次讀只要記住 Rule of Zero 就可以往下走。

## 執行範例

需要支援 C++17 的編譯器。

除了 `01-class-and-object/split/` 和 `10-final-project/`，每個 `.cpp` 都是獨立的程式，可以單獨編譯：

```bash
g++ -std=c++17 -Wall -Wextra 07-polymorphism/01_virtual.cpp -o demo
./demo
```

有 `make` 的話：

```bash
make          # 編譯全部，放在 build/
make run      # 編譯並依序執行全部
make clean    # 刪除 build/
```

使用 Visual Studio（MSVC）時，請加上 `/std:c++17 /utf-8`，否則中文註解可能造成編譯問題。

## 四個核心觀念

| 觀念 | 一句話 | 章節 |
|---|---|---|
| **Encapsulation** | 把 data 藏起來，只開放安全的操作 | Ch3 |
| **Abstraction** | 只說明能做什麼，不暴露怎麼做 | Ch7 |
| **Inheritance** | 用 is-a 關係沿用並擴充既有的 class | Ch6 |
| **Polymorphism** | 同一個呼叫，依實際型別有不同行為 | Ch7 |
