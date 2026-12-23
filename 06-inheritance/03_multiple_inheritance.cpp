// multiple inheritance、diamond problem、virtual inheritance
#include <iostream>

// --- 沒有 virtual inheritance：Copier 裡有兩份 Device ---
struct Device {
    int id = 0;
};
struct Scanner : Device {};
struct Printer : Device {};
struct Copier : Scanner, Printer {};

// --- 有 virtual inheritance：只有一份 Device ---
struct VScanner : virtual Device {};
struct VPrinter : virtual Device {};
struct VCopier : VScanner, VPrinter {};

int main() {
    Copier c;
    // c.id = 1;  // compile error：ambiguous，不知道是哪一份 id
    c.Scanner::id = 1;
    c.Printer::id = 2;
    std::cout << "without virtual: " << c.Scanner::id << " " << c.Printer::id << "\n";

    VCopier v;
    v.id = 7;  // 只有一份，不會 ambiguous
    std::cout << "with virtual:    " << v.VScanner::id << " " << v.VPrinter::id << "\n";
}
