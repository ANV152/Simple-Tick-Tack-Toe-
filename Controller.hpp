#include <iostream>
#include <vector>
#include <map>
#include <utility>
#include "SpelModel.hpp"
#include "MyView.hpp"
#include "ZetCommand.hpp"
#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

namespace my_name{
class Controller
{
    private:
        SpelModel *model; 
        MyView *view;
        
        bool use_sfml;
        int player;
        std::pair<bool, char> isGameOver(std::vector<std::vector<char>>  bord) 
        {
        // Implementeer logica om te controleren of het spel voorbij is
        // (bijvoorbeeld winnaar bepalen, gelijkspel, enz.)
        // Return true als het spel voorbij is, anders false.
            char value;
            if(player % 2 == 0)
            {
                value = 'x';
            }
            else if(player % 2 == 1)
            {
                value = 'o';
            }
            bool leeg_plekken = false;
            //----------------- CHECK ROWS ----------------------
            for(auto & row : bord)
            {
                char first_unit = row[0];
                bool lijn = true; 
                for( char unit_next : row)
                {
                    if(unit_next == ' ')
                    {
                        leeg_plekken = true;
                        lijn = false;
                        break;
                    }
                    if (unit_next != first_unit)
                    {
                        lijn = false;
                        
                    }
                }
                if(lijn)
                {
                    return std::make_pair(true, value);
                }
            }
            //------------------- CHECK COLUMNS --------------
            bool column = false;
            for(int i = 0; i < 3; i++)
            {
                char first_unit = bord[0][i];
                if(first_unit == ' ')
                    {
                        continue;
                    }
                column = true;
                for(int j = 0; j < 3;j++)
                {
                    
                    if(bord[j][i] != first_unit)
                    {
                        column = false;
                        break;
                    }
                }
                if(column)
                {
                    return std::make_pair(true, value);
                }
            }
            //------------- CHECK DIAGONALS --------------
        
            if (bord[1][1] != ' ')
            {
                char center = bord[1][1];
                if(bord[0][0] == center && bord[2][2] == center)
                {
                    return std::make_pair(true, center);
                }
                if(bord[2][0] == center && bord[0][2] == center)
                {
                    return std::make_pair(true, center);
                }
            }

            return std::make_pair(false, value); // Tijdelijke implementatie
    }

    void getUserMove() {
        // Implementeer logica om gebruikersinvoer te verkrijgen
        // (bijvoorbeeld muis- of toetsenbordinvoer voor SFML, tekstinvoer voor text-only)
        // Update het model (TicTacToeGame) op basis van de invoer.
        
            char value;
            std::vector<int> coord;
            std::pair<int, std::vector<int>> handled_input = view->doneMetInvoer();
            if(player % 2 == 0){
                value = 'x';
            }
            else if(player % 2 == 1)
            {
                value = 'o';
            }
            
            if(handled_input.first == 1)
            {
                
                coord = handled_input.second;
                if(model->checkPlek(coord[0],coord[1],value) )
                {
                    ++player;
                }
                auto command = new ZetCommand(model->getZets(), coord, value, model);
                
                command->execute();
                
            
                
            }
            else if(handled_input.first == 2)
            {
                auto command = new ZetCommand(model->getZets(), coord, value, model);
                command->undo();
                player--;
            
            }
        }

    
    public:
        Controller(SpelModel &model, MyView &view) : 
        model(&model), 
        view(&view), 
 
        player(0)
        {
            use_sfml = false; // Initialize use_sfml to false
                  // Initialize player to some default value
            //initialize map here below: Ik maak deze map geen constexpr omdat het eenn kleine map is en het hoeft niet tijdens compiletime worden berekend
        
        }
        void playGame() {
        while (!isGameOver(model->getBoard()).first) {
            view->displayBoard(model->getBoard());
            getUserMove();
        }
        player--;
        char value;
        if(player % 2 == 0){
                value = 'x';
            }
        else if(player % 2 == 1)
        {
            value = 'o';
        }
        view->displayGameOver(model->getBoard(), value);

    }
        
};
}
#endif