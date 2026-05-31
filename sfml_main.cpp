#include "Command.hpp"
#include "SpelModel.hpp"
#include "GameStateManager.hpp"
#include "SFML_view.hpp"
#include "SFML_Controller.hpp"
#include "CommandHandler.hpp"
using namespace  my_name;
int main_game(){
    std::unique_ptr<SpelModel> model = std::make_unique<SpelModel>();
    std::unique_ptr<SFMLView> view = std::make_unique<SFMLView>();
    std::unique_ptr<Controller> controller=std::make_unique<Controller>(view.get());
    std::unique_ptr<GameStateManager> gameStateManager = std::make_unique<GameStateManager>();
    gameStateManager.get()->setCurrentState(GameState::PLAYING);
    std::unique_ptr<CommandHandler> cmdHandler = std::make_unique<CommandHandler>(model.get());
    // GameStateManager *gameStateManager;
    while (view->isWindowOpen()){

        
        Command *command = controller->handle_input(cmdHandler.get(), view.get(),gameStateManager.get());
        sf::sleep( sf::milliseconds( 40 ));

        if (command != nullptr){
            command->execute(model.get());
        }
        GameState *curr_gameState_ptr = gameStateManager.get()->getCurrentState().get();
        if(curr_gameState_ptr){
            GameState curState = *curr_gameState_ptr;
            switch (curState)
            {
            case GameState::PLAYING:
                    std::cout << "PLAYING\n";
                    
                    if(model.get()->gameOver){
                        gameStateManager.get()->setCurrentState(GameState::GAME_OVER);
                    }
                    view->displayBoard(model->getGameState().first);
                break;
            case GameState::GAME_OVER:
                    std::cout << "GAME OVER\n";
                    view->displayGameOver(model->getGameState().first, model->winner);
                    break;
            default:
                break;
            }     
            
        }
        
        sf::sleep( sf::milliseconds( 40 ));
    }
    return 0;
}