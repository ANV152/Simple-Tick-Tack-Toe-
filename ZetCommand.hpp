#ifndef ZET_COMMAND_HPP
#define ZET_COMMAND_HPP
#include <iostream>
#include <vector>

#include "Command.hpp"
#include "Zet.hpp"
#include "SpelModel.hpp"
#include <iostream>
#include <vector>
#include "Zet.hpp"


namespace my_name {

class ZetCommand : public Command {
private:
    std::vector<int> x_y;
    
    ZetCommand* currentCommand;    // Use a pointer to ZetCommand
    int currentState = 0;
    char value; // Add value as a member
    char beforeval;
    bool undone = false;

public:
    ZetCommand(std::vector<int>& x_y);
    virtual void execute(SpelModel * model) override;
    virtual void undo() override;
    virtual void redo();
};

ZetCommand::ZetCommand(std::vector<int>& x_y)
    : x_y(x_y)  {}



void ZetCommand::execute(SpelModel * model) {
    if (!undone) {
        value = (model->getGameState().second + 1) % 2 == 0? 'x' : 'o';

        if(model->makeMove(x_y,value))
        {
            std::cout<< "Goed positie \n";
        }
         
        // Create a new ZetCommand and push it to cmdList
        
    } 
    else{

        if(model->makeMove(x_y, value, true)){
            return;
        };
    }
}

void ZetCommand::undo() {
    
        // Undo the current command and update currentState
        beforeval = value;
        value = ' ';
        undone = true;
        
    
}

void ZetCommand::redo() {
   
        // Redo the next command and update currentState
    value = beforeval; 
    undone = false;       
   
}

} // namespace my_name

#endif