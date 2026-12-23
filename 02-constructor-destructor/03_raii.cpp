// RAII：constructor 取得資源，destructor 釋放資源
#include <iostream>
#include <stdexcept>

class Connection {
public:
    Connection() { std::cout << "  open connection\n"; }
    ~Connection() { std::cout << "  close connection\n"; }

    // 一條 connection 不應該被複製（Ch4 會細講 = delete）
    Connection(const Connection&) = delete;
    Connection& operator=(const Connection&) = delete;

    void send(int data) {
        if (data < 0) {
            throw std::invalid_argument("negative data");
        }
        std::cout << "  send " << data << "\n";
    }
};

void job(int data) {
    Connection conn;
    if (data == 0) {
        std::cout << "  nothing to do\n";
        return;  // 提早 return，destructor 照樣執行
    }
    conn.send(data);  // 可能 throw，destructor 照樣執行
}

int main() {
    for (int data : {42, 0, -1}) {
        std::cout << "job(" << data << ")\n";
        try {
            job(data);
        } catch (const std::invalid_argument& e) {
            std::cout << "  caught: " << e.what() << "\n";
        }
    }
}
