// shared_ptr：多個擁有者，用 reference count 計數
// weak_ptr：只觀察，不增加 count，用來打破 cycle
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Team;

class Player {
public:
    explicit Player(const std::string& name) : name_(name) {}
    ~Player() { std::cout << "  - Player " << name_ << "\n"; }

    void join(const std::shared_ptr<Team>& team) { team_ = team; }
    void printTeam() const;  // 要等 Team 定義完才能寫內容

private:
    std::string name_;
    std::weak_ptr<Team> team_;  // 如果改成 shared_ptr，兩邊互相抓住，永遠不會釋放
};

class Team {
public:
    explicit Team(const std::string& name) : name_(name) {}
    ~Team() { std::cout << "  - Team " << name_ << "\n"; }

    const std::string& name() const { return name_; }
    void add(const std::shared_ptr<Player>& p) { players_.push_back(p); }

private:
    std::string name_;
    std::vector<std::shared_ptr<Player>> players_;
};

void Player::printTeam() const {
    // lock()：object 還在就得到 shared_ptr，否則得到空的
    if (auto team = team_.lock()) {
        std::cout << name_ << " plays for " << team->name() << "\n";
    } else {
        std::cout << name_ << " has no team\n";
    }
}

int main() {
    auto amy = std::make_shared<Player>("Amy");
    {
        auto team = std::make_shared<Team>("Tigers");
        team->add(amy);
        amy->join(team);

        std::cout << "amy use_count  = " << amy.use_count() << "\n";
        std::cout << "team use_count = " << team.use_count() << "\n";
        amy->printTeam();
        std::cout << "leaving block\n";
    }
    amy->printTeam();
    std::cout << "leaving main\n";
}
