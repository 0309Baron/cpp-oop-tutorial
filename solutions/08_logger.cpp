// Ch8 練習解答：可以替換格式的 Logger
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

class Formatter {
public:
    virtual ~Formatter() = default;
    virtual std::string format(const std::string& message) const = 0;
};

class PlainFormatter : public Formatter {
public:
    std::string format(const std::string& message) const override { return message; }
};

class TagFormatter : public Formatter {
public:
    explicit TagFormatter(const std::string& tag) : tag_(tag) {}
    std::string format(const std::string& message) const override {
        return "[" + tag_ + "] " + message;
    }

private:
    std::string tag_;
};

class Logger {
public:
    explicit Logger(std::unique_ptr<Formatter> formatter) { setFormatter(std::move(formatter)); }

    void setFormatter(std::unique_ptr<Formatter> formatter) {
        if (!formatter) {
            throw std::invalid_argument("formatter is null");
        }
        formatter_ = std::move(formatter);  // 舊的 formatter 自動被 delete
    }

    void log(const std::string& message) const {
        std::cout << formatter_->format(message) << "\n";
    }

private:
    std::unique_ptr<Formatter> formatter_;
};

int main() {
    Logger logger(std::make_unique<PlainFormatter>());
    logger.log("server started");
    logger.setFormatter(std::make_unique<TagFormatter>("WARN"));
    logger.log("disk almost full");
}
