
#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP
#include <iostream>
#include <vector>
#include <algorithm>
#include <sstream>
#include <map>
#include <string>
#include <utility>
#include "SpelModel.hpp"
#include "ZetCommand.hpp"
#include  "CommandHandler.hpp"

namespace my_name{
class Controller
{
    private:
        
        std::map<int, std::vector<int>> map_coord;
      
        int player = 0;
         
    public:
        Controller() {
            int count = 1;
        for( int i = 2; i >= 0; i--)
        {
            for( int j = 0; j <= 2; j++)
            {
                map_coord[count].push_back(i);
                map_coord[count].push_back(j);
                count++;
            }
        }
        }
        Command* handle_input(CommandHandler* cmdHandler) {
            std::string input;
            std::getline(std::cin, input);
            
            // Check if input is a single character
            if (input.length() == 1) {
                char plus_min = input[0];
                if (plus_min == '-') {
                    std::cout << "Undone" << std::endl;
                    cmdHandler->undoCommand();
                    return cmdHandler->getCommand();
                } else if (plus_min == '+') {
                    cmdHandler->redoCommand();
                    std::cout << "Redone" << std::endl;
                    return cmdHandler->getCommand();
                }
            }

            // Check if it's an integer
            try {
                int location = std::stoi(input);
                if (location < 10 && location > 0) {
                    std::vector<int> coord = map_coord[location];
                    auto* cmd = new ZetCommand(coord);
                    cmdHandler->addComand(cmd);
                    return cmdHandler->getCommand();
                }
            } catch (...) {
                // Invalid input
                std::cout << "Invalid input" << std::endl;
                return nullptr; 
            }

            // Invalid input
            std::cout << "Invalid input" << std::endl;
            return nullptr; 
}

             
        
};
}
#endif