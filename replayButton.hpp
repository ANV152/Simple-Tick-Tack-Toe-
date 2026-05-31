#ifndef _MY_BUTTON_HPP
#define _MY_BUTTON_HPP
#include <SFML/Graphics.hpp>
#include <iostream>
namespace my_name{
class replayButton{
    private:
        sf::Vector2f position; 
        sf::Vector2f size;
        sf::Texture texture;
        sf::Sprite  button;
        
    public:
        replayButton(sf::Vector2f position ):
        position{position}{
            
            button.setPosition(position);
            
            
            button.setScale(sf::Vector2f(0.2f, 0.2f));
        }
        int id;
        void draw(sf::RenderWindow & window ) ;
        sf::Sprite get_shape();
        sf::Vector2f get_Position();
        sf::Vector2f get_Size();
        sf::Vector2f get_rightEnd();
        void setTexture( sf::Texture & texture);
};
}
#endif