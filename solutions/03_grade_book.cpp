// Ch3 練習解答：GradeBook
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

class GradeBook {
public:
    explicit GradeBook(const std::string& course) : course_(course) { ++count_; }

    void add(int score) {
        if (score < 0 || score > 100) {
            throw std::invalid_argument("score must be 0-100");
        }
        scores_.push_back(score);
    }

    // 沒有修改 object，所以是 const
    double average() const {
        if (scores_.empty()) {
            throw std::logic_error("no scores yet");
        }
        double sum = 0;
        for (int s : scores_) {
            sum += s;
        }
        return sum / scores_.size();
    }

    const std::string& course() const { return course_; }

    static int count() { return count_; }

private:
    inline static int count_ = 0;
    std::string course_;
    std::vector<int> scores_;
};

// 能用 const reference 接收，代表 const 都加對了
void report(const GradeBook& book) {
    double avg = book.average();  // 可能 throw，所以先算好再輸出
    std::cout << book.course() << ": " << avg << "\n";
}

int main() {
    GradeBook math("Math");
    GradeBook art("Art");
    math.add(80);
    math.add(95);
    report(math);

    try {
        math.add(120);
    } catch (const std::invalid_argument& e) {
        std::cout << "error: " << e.what() << "\n";
    }
    try {
        report(art);
    } catch (const std::logic_error& e) {
        std::cout << "error: " << e.what() << "\n";
    }
    std::cout << "books: " << GradeBook::count() << "\n";
}
