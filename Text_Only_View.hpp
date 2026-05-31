#ifndef TEXT_ONLY_VIEW_HPP
#define TEXT_ONLY_VIEW_HPP   

#include <iostream>
#include <utility>
#include "MyView.hpp"
namespace my_name
{
class TextOnlyView: public MyView
{
   
    public:
    TextOnlyView(){
            }
    void displayBoard(const std::vector<std::vector<char>> &board)  override {
        // Implement text-based rendering here
        
        for (const auto &row : board) {
            int count = 0;
            for (char cell : row) {
                std::cout << cell;
                if(count < 2)
                {
                    std::cout << " | ";
                }
                count++;
            }
            std::cout << "\n";
            std::cout << "---------\n";
            
        }
        std::cout << "==================\n";
        std::cout << "| Gebruik '-' om de laatste zet ongedaan te maken | \n";
        std::cout << "| Gebruik '+' om de laatste ongedaan zet te herstellen | \n";
        std::cout << "Voer een nummer van 1 t/m 9 \nwaar 1 linksonder zit en 9 rechtsboven:";
        
    }
    void displayGameOver(const std::vector<std::vector<char>> &board, char who)  override
    {
        for (const auto &row : board) {
            int count = 0;
            for (char cell : row) {
                std::cout << cell;
                if(count < 2)
                {
                    std::cout << " | ";
                }
                count++;
            }
            std::cout << "\n";
            
        }
        std::cout << "-------------\n";
        std::cout << "De winnar is " << who << std::endl;
        std::cout << "Congrats!!";
    }   
   

};
}

#endif
