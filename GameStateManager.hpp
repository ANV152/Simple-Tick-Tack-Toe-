
#ifndef _GAMESTATE_HPP
#define _GAMESTATE_HPP
#include <memory>
#include <iostream>
enum  GameState {
    MENU,
    PLAYING,
    PAUSED,
    GAME_OVER
};

class GameStateManager {
private:
    std::shared_ptr<GameState> currentState;

public:
    void setCurrentState(const GameState& state) {
        currentState = std::make_shared<GameState>(state);
    }

    std::shared_ptr<GameState> getCurrentState() const {
        std::cout<< "Entered in currenstate() \n";
        return currentState;
    }
};
#endif
