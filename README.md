# C++ OOP 教材

一份循序漸進的 C++ 物件導向教材，從 class 到 polymorphism。每章都有講解、可以直接執行的範例，以及附解答的練習題。

說明用中文，專有名詞保留英文，中文對照請看[術語表](CHEATSHEET.md#術語中英對照)。

## 怎麼使用這個 repo

### 1. 下載到自己的電腦

用 git：

```bash
git clone https://github.com/0309Baron/cpp-oop-tutorial.git
cd cpp-oop-tutorial
```

沒有 git 的話，按這個頁面上方綠色的 **Code** → **Download ZIP**，解壓縮後在該資料夾開啟終端機。

### 2. 確認有 C++ 編譯器

```bash
g++ --version
```

有印出版本就可以往下走（需要支援 C++17，g++ 8 以上即可）。如果找不到指令：

| 系統 | 安裝方式 |
|---|---|
| Windows | 安裝 [MSYS2](https://www.msys2.org/)，在它的 UCRT64 終端機執行 `pacman -S mingw-w64-ucrt-x86_64-gcc`，再把 `C:\msys64\ucrt64\bin` 加入 PATH |
| macOS | 執行 `xcode-select --install` |
| Ubuntu / WSL | 執行 `sudo apt install g++ make` |

### 3. 跑第一個範例

```bash
g++ -std=c++17 -Wall -Wextra 01-class-and-object/01_first_class.cpp -o demo
./demo
```

（在 Windows 的命令提示字元 cmd 裡，第二行改成 `demo`。）

看到這個結果就成功了：

```text
RawAccount balance: -99999
Bob: 150
withdraw(1000) rejected
Bob: 150
```

想跑其他範例，換掉 `.cpp` 的路徑就好。講解範例中，只有兩個程式由多個檔案組成，要一起編譯：

```bash
g++ -std=c++17 01-class-and-object/split/main.cpp 01-class-and-object/split/BankAccount.cpp -o demo
g++ -std=c++17 10-final-project/main.cpp 10-final-project/Asset.cpp 10-final-project/Portfolio.cpp -o demo
```

有 `make` 的話，可以一次跑完全部：

```bash
make run      # 編譯並依序執行所有範例和練習解答
make clean    # 刪除編譯結果
```

> 使用 Visual Studio（MSVC）時，請加上 `/std:c++17 /utf-8`，否則中文註解可能造成編譯問題。

### 4. 怎麼讀

每一章是一個資料夾，裡面有：

- `README.md`：講解，在 GitHub 上點進資料夾就會直接顯示
- `01_xxx.cpp`、`02_xxx.cpp`：講解裡用到的完整範例

練習題在每章最後，實作題的參考解答統一放在 [`solutions/`](solutions)。

建議的步驟：

1. 讀該章的 `README.md`
2. 編譯並執行對應的 `.cpp`，和講解裡的結果對照
3. 打開 `.cpp`，如果有標著 `// compile error` 的程式碼，取消註解再編譯，看編譯器會說什麼
4. 做該章最後的練習，寫完再看解答
5. 忘記語法時，查 [Cheatsheet](CHEATSHEET.md)

依你的情況選擇路線：

| 情況 | 讀哪些 |
|---|---|
| 第一次學 OOP | Ch1 → Ch10 照順序 |
| 想先掌握核心 | Ch1、2、3、6、7，其餘之後再補 |
| 已經會 Java 或 Python 的 OOP | 重點放在差異最大的 Ch1 第 2 節、Ch2、Ch4、Ch7、Ch8 |

Ch4 最難，第一次讀只要理解 Rule of Zero 就可以往下走，之後再回來看細節。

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
| [Cheatsheet](CHEATSHEET.md) | 術語中英對照、語法範本、C++ / Java / Python 對照、常見錯誤訊息 |

## 適合誰

已經會 C++ 的基本語法：變數、迴圈、function、`string`、array、pointer。

不需要先學過其他語言的 OOP。如果學過 Java 或 Python，文中會標出「看起來一樣，其實不同」的地方；沒學過的話，跳過這些對照不影響理解。

## 四個核心觀念

| 觀念 | 一句話 | 章節 |
|---|---|---|
| **Encapsulation** | 把 data 藏起來，只開放安全的操作 | Ch3 |
| **Abstraction** | 只說明能做什麼，不暴露怎麼做 | Ch7 |
| **Inheritance** | 用 is-a 關係沿用並擴充既有的 class | Ch6 |
| **Polymorphism** | 同一個呼叫，依實際型別有不同行為 | Ch7 |
