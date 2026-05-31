#ifndef _RESET_COMMAND_HPP
#define _RESET_COMMAND_HPP
#include "Command.hpp"
namespace my_name{
class ResetGameCmd : public Command{
    private:
        bool undone = false;
        std::vector<std::vector<char>> gameState;
    public:
        ResetGameCmd(){}
        void execute(SpelModel * model){
            if(!undone){
                 gameState.clear();
            
            // Copy the game state from the model
            const auto& modelGameState = model->getGameState().first;
            for (const auto& row : modelGameState) {
                gameState.push_back(row);
            }
            
            // Reset the game state in the model
            model->reset();
            }
            else{
                for(unsigned int i = 0 ; i < gameState.size(); i++)
                {
                    for(unsigned int j = 0 ; j < gameState[i].size(); j++)
                    {
                        if(model->makeMove(std::vector<int>(i,j), gameState[i][j])){
                            continue;
                        }
                    }
                }
            }
                
        }
        void undo(){
            undone = true;
            return;
        }
        void redo(){
            undone = false;
            return;
        }
};       
}
#endif