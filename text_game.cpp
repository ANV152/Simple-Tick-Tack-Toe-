
#include "Command.hpp"
#include "Text_Only_View.hpp"
#include "Text_controller.hpp"
#include "CommandHandler.hpp"
#include "SpelModel.hpp"
#include "GameStateManager.hpp" 
using namespace  my_name;
int main_game(){
    std::unique_ptr<SpelModel> model = std::make_unique<SpelModel>();
    std::unique_ptr<TextOnlyView> view = std::make_unique<TextOnlyView>();
    std::unique_ptr<Controller> controller=std::make_unique<Controller>();
    std::unique_ptr<CommandHandler> cmdHandler = std::make_unique<CommandHandler>(model.get());
    
while(!model->gameOver){
     view->displayBoard(model->getGameState().first);
    Command *command = controller->handle_input(cmdHandler.get());

    if (command != nullptr){
            command->execute(model.get());
        }
   
}
 view->displayGameOver(model->getGameState().first, model->winner);
    return 0;
}