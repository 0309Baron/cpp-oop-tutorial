// Ch7 練習解答：Notifier
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Notifier {
public:
    virtual ~Notifier() = default;
    virtual void send(const std::string& message) const = 0;
};

class EmailNotifier : public Notifier {
public:
    explicit EmailNotifier(const std::string& address) : address_(address) {}
    void send(const std::string& message) const override {
        std::cout << "[email to " << address_ << "] " << message << "\n";
    }

private:
    std::string address_;
};

class SmsNotifier : public Notifier {
public:
    explicit SmsNotifier(const std::string& phone) : phone_(phone) {}
    void send(const std::string& message) const override {
        // 簡訊有長度限制，只取前 10 個字元
        std::cout << "[sms to " << phone_ << "] " << message.substr(0, 10) << "\n";
    }

private:
    std::string phone_;
};

// 新增通知方式時，這個 function 完全不用改
void sendAll(const std::vector<std::unique_ptr<Notifier>>& notifiers,
             const std::string& message) {
    for (const auto& n : notifiers) {
        n->send(message);
    }
}

int main() {
    std::vector<std::unique_ptr<Notifier>> notifiers;
    notifiers.push_back(std::make_unique<EmailNotifier>("amy@example.com"));
    notifiers.push_back(std::make_unique<SmsNotifier>("555-0100"));
    sendAll(notifiers, "Class starts at 9:00");
}
