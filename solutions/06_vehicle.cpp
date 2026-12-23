// Ch6 練習解答：Vehicle 與 ElectricCar
#include <iostream>
#include <string>

class Vehicle {
public:
    Vehicle(const std::string& name, int speed) : name_(name), speed_(speed) {}

    double hoursFor(int km) const { return static_cast<double>(km) / speed_; }

    void print() const { std::cout << name_ << ", " << speed_ << " km/h\n"; }

private:
    std::string name_;
    int speed_;
};

class ElectricCar : public Vehicle {
public:
    ElectricCar(const std::string& name, int speed, int range)
        : Vehicle(name, speed), range_(range) {}

    bool canReach(int km) const { return km <= range_; }

    void print() const {
        Vehicle::print();  // 沿用 base class 的輸出，再補上自己的部分
        std::cout << "  range " << range_ << " km\n";
    }

private:
    int range_;
};

int main() {
    ElectricCar car("Volt", 100, 400);
    car.print();
    std::cout << "250 km takes " << car.hoursFor(250) << " hours\n";
    std::cout << std::boolalpha;
    std::cout << "reach 350 km: " << car.canReach(350) << "\n";
    std::cout << "reach 500 km: " << car.canReach(500) << "\n";
}
