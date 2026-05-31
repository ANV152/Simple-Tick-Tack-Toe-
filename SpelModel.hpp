
#ifndef SPEL_MODEL_HPP
#define SPEL_MODEL_HPP
#include <vector>
#include <iostream>
#include <stack>


#include "Command.hpp"
namespace my_name{
class SpelModel {
private:
    // int player;
    std::pair<std::vector<std::vector<char>>, int> gameState; // A 2D vector of integers and the player number
    std::pair<bool, char> isGameOver(std::vector<std::vector<char>>  bord, char value) 
        {
        // Implementeer logica om te controleren of het spel voorbij is
        // (bijvoorbeeld winnaar bepalen, gelijkspel, enz.)
        // Return true als het spel voorbij is, anders false.
            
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

public:
    SpelModel(){
        gameState.first = std::vector<std::vector<char>>(3, std::vector<char>(3, ' '));
        gameState.second = 0;
    }
    ~SpelModel(){}
    bool gameOver = false;
    char winner;
    
    bool checkPlek(int x,int  y, char value)
    {
        if(gameState.first[x][y] == ' ' || value == ' ' )
        {
            return true;
        }
        return false;
    }
    bool makeMove(std::vector<int> where, char value, bool undone = false) {
        std::cout << "Entering the function\n" ;
    
        if (where.size() == 2 && where[0] >= 0 && where[0] < 3 && where[1] >= 0 && where[1] < 3) {
            // Perform the move only if the indices are valid
            std::cout << "Good coordinates \n" ;
            if (checkPlek(where[0], where[1], value)) {
                std::cout << "before gameState update \n" ;
                gameState.first[where[0]][where[1]] = value;
                std::cout << "after gameState update \n" ;
                //zetHistory.emplace_back(Zet{where, value});
                if(undone){
                    gameState.second--;
                    if (gameState.second < 0 ){
                        gameState.second = 0;
                    }
                    
                    return true;
                }
                gameState.second++;
                if(isGameOver(gameState.first, value).first){
                    gameOver = true;
                    winner = value;
                    return true;
                }
                return true;

            } else {
                return false;
            }
        } 
        return false;
}
void print_board(){
    for(auto &row : gameState.first){
            for(char val : row){
                std::cout<< "VAL  " << val<< std::endl;
                
            }
        }
}
    void reset(){
        for(unsigned int i = 0 ; i < gameState.first.size(); i++)
        {
            for(unsigned int j = 0; j < gameState.first[i].size(); j++)
            {
                gameState.first[i][j] = ' ';
            }
        }
        gameState.second = 0;
        gameOver = false;
    }
    void updateGameState(int ply){
        gameState.second = ply;
    }
    std::pair<std::vector<std::vector<char>>, int> getGameState() {
        return gameState;
    }
    
};
}
#endif