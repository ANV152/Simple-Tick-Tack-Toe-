#include <iostream>
#ifndef ZET_HPP
#define ZET_HPP
namespace my_name{
class Zet {
private:
    std::vector<int> x_y;
    char value;

public:
    Zet(std::vector<int> x_y, char value) : x_y(x_y), value(value) {}

    std::vector<int> getCoordinates() const {
        return x_y;
    }

    char getValue() const {
        return value;
    }
};
}
#endif