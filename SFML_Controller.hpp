
#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP
#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <utility>
#include <unordered_map>
#include "SFML_view.hpp"
#include "ZetCommand.hpp"
#include "resetGameCommand.hpp"
#include "Cell.hpp"
#include "replayButton.hpp"
#include "CommandHandler.hpp"
#include "GameStateManager.hpp"
namespace my_name{
    
class Controller
{
    private:
         
        SFMLView *view;
        int player = 0;
        replayButton repButton;
        float wndw_height, wndw_width;      
        std::vector<Cell> Virtualcells;
        bool click;
        sf::Texture texture;
        int x_click, y_click;                  
        std::map<int, std::vector<int>> map_coord;


    public:
        Controller(SFMLView *view): view(view),
        player(0),repButton(sf::Vector2f(250, 250)) 
        {
            
            if(!texture.loadFromFile("replayIcon.png")){
                std::cout << "didnt load\n";
            }
           
           
            // Initialize use_sfml to false
                  // Initialize player to some default value
            //initialize map here below: Ik maak deze map geen constexpr omdat het eenn kleine map is en het hoeft niet tijdens compiletime worden berekend
             wndw_height = view->getWindow().getSize().y;
            wndw_width = view->getWindow().getSize().x;
            float cellWidth = wndw_width / 3.0;
            float cellHeight = wndw_height / 3.0;
            float borderThickness = 5.0f;
            int countID = 0;
            for (int i = 0; i < 3; i++)
            {
                float y = i * cellHeight;
                for (int j = 0; j < 3; j++)
                {
                    
                    float x = j * cellWidth;
                    Cell cell(sf::Vector2f(x + borderThickness, y + borderThickness),
                    sf::Vector2f(cellWidth - 2 * borderThickness, cellHeight - 2 * borderThickness));
                    cell.id = ++countID;
                    Virtualcells.push_back(cell);
                }
                
            }
            int count = 1;
            for( int i = 0; i <= 2; i++)
            {
                for( int j = 0; j <= 2; j++)
                {
                    map_coord[count].push_back(i);
                    map_coord[count].push_back(j);
                    count++;
                }
            }
            

        }
        std::string eventTypeToString(sf::Event::EventType eventType) {
     static const std::unordered_map<sf::Event::EventType, std::string> eventTypeMap = {
        {sf::Event::Closed, "Closed"},
        {sf::Event::Resized, "Resized"},
        {sf::Event::LostFocus, "LostFocus"},
        {sf::Event::GainedFocus, "GainedFocus"},
        {sf::Event::TextEntered, "TextEntered"},
        // Add more event types as needed
    };

    auto it = eventTypeMap.find(eventType);
    return (it != eventTypeMap.end()) ? it->second : "Unknown";
}
        // Implementeer logica om gebruikersinvoer te verkrijgen
        // (bijvoorbeeld muis- of toetsenbordinvoer voor SFML, tekstinvoer voor text-only)
        // Update het model (TicTacToeGame) op basis van de invoer.
            // just make a new command which is zeCommand
        Command * handle_input(CommandHandler * cmdHandler, SFMLView *view_ , GameStateManager *state) {
            
            repButton.setTexture(texture);
            sf::Event event;
            std::cout << "Entering the Handle_input() \n";
            view_->getWindow().pollEvent(event);
                // std::cout << "The following event happened: " <<  eventTypeToString(event.type) << "\n";;
            if (event.type == sf::Event::Closed) {
                    view_->getWindow().close();
                }
            std::cout << "Getting current gamestate POINTER \n";
            GameState *current_gamestate_ptr = state->getCurrentState().get();
            std::cout << "we got the POINTER \n";
            if(current_gamestate_ptr){

                GameState current_gamestate = *current_gamestate_ptr;
                switch (current_gamestate)
                {
                case GameState::PLAYING :
                std::cout << "Current State in switch \n";
                    if(event.type == sf::Event::MouseButtonPressed){
                        std::cout << "BUTTON PRESSED!! " << std::endl;
                        if(event.mouseButton.button == sf::Mouse::Left){
                            // std::cout << "Mouse clicked \n";
                            sf::Vector2f mousePos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(view_->getWindow()));
                            for(auto & cell : Virtualcells){
                                sf::FloatRect bounds = cell.get_shape().getGlobalBounds();
                                if(bounds.contains(mousePos.x, mousePos.y)){
                                    std::vector<int> coord = map_coord[cell.id];
                                    // char val = player % 2 == 0 ? 'x' : 'o';
                                    
                                    auto *cmd = new ZetCommand(coord);
                                    // std::cout << "Clicked at cell nr: " << cell.id << " With coordinates: x: "<< coord[0] <<" y: "<< coord[1] <<std::endl;
                                    cmdHandler->addComand(cmd);
                                    // std::cout << "Command added \n";
                                    player++;
                                    // std::cout << "Getting command\n";
                                    Command *new_cmd = cmdHandler->getCommand();
                                    if (new_cmd == nullptr) {
                                        // std::cout << "Error: Null command received\n";
                                    } else {
                                        // std::cout << "Command type: " << typeid(*new_cmd).name() << "\n";
                                    }
                                    // std::cout << "we got the new command command\n";
                                    return new_cmd;
                                }                            
                                }   
                            }
                        }
                    
                    if(sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) || sf::Keyboard::isKeyPressed(sf::Keyboard::RControl)){
                        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Z)){
                            
                            cmdHandler->undoCommand();
                            player--;
                            return cmdHandler->getCommand();
                        }
                    }
                    if(sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) || sf::Keyboard::isKeyPressed(sf::Keyboard::RControl)){
                        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Y)){
                            cmdHandler->redoCommand();
                            player++;
                            return cmdHandler->getCommand();
                        }
                    }
                    break;
                case GameState::GAME_OVER:
                    
                    
                    if(event.type == sf::Event::MouseButtonPressed){
                        
                       
                        if(event.mouseButton.button == sf::Mouse::Left){
                            // std::cout << "Mouse clicked \n";
                                sf::Vector2f mousePos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(view_->getWindow()));

                                sf::FloatRect bounds = repButton.get_shape().getGlobalBounds();

                                if(bounds.contains(mousePos.x,mousePos.y)){
                                     std::cout << " ============ ===== BUTTON PRESSED!! in GAME OVER ==============================" << std::endl;
                                    auto *cmd = new ResetGameCmd();
                                    cmdHandler->addComand(cmd);
                                    state->setCurrentState(GameState::PLAYING);
                                    return cmdHandler->getCommand();

                                }

                            }
                        }
                   
                default:
                    break;
                }    
                }    
                    

                return player == 0 ? nullptr : cmdHandler->getCommand();
            }
                
};
}
#endif