// const member function：承諾不修改 object
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

class Playlist {
public:
    void add(const std::string& song) { songs_.push_back(song); }

    std::size_t size() const { return songs_.size(); }

    // const overload：同名，一個給 const object，一個給非 const object
    const std::string& at(std::size_t i) const { return songs_.at(i); }
    std::string& at(std::size_t i) { return songs_.at(i); }

private:
    std::vector<std::string> songs_;
};

// 參數是 const reference，所以裡面只能呼叫 const member function
void printAll(const Playlist& list) {
    for (std::size_t i = 0; i < list.size(); ++i) {
        std::cout << i << ": " << list.at(i) << "\n";
    }
    // list.add("x");      // compile error：add 不是 const
    // list.at(0) = "x";   // compile error：選到 const 版本
}

int main() {
    Playlist list;
    list.add("Song A");
    list.add("Song B");
    list.at(1) = "Song C";  // 選到非 const 版本，可以修改
    printAll(list);
}
