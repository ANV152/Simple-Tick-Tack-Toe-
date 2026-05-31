#ifndef MY_VIEW_HPP
#define MY_VIEW_HPP

#include <vector>

namespace my_name {

class MyView {
private:
    int x, y;

public:
    MyView(){};
    virtual void displayBoard(const std::vector<std::vector<char>> &board)  = 0;
    virtual void displayGameOver(const std::vector<std::vector<char>> &board, char who)  = 0;
    
};

} // namespace my_name

#endif
