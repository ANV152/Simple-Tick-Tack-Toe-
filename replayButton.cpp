#include "replayButton.hpp"


namespace my_name{
    void replayButton::draw(sf::RenderWindow & window ) {
        
        window.draw(button);
    }
    sf::Sprite replayButton::get_shape(){
        return button;
    }
    sf::Vector2f replayButton::get_Position(){
        return(position);
    }
    sf::Vector2f replayButton::get_Size(){
        return size;
    }
    sf::Vector2f replayButton::get_rightEnd(){
        sf::Vector2f len;
        len.x = position.x + size.x;
        len.y = position.y + size.y;
        return(len);
    }
    void replayButton::setTexture( sf::Texture& texture){
        button.setTexture(texture);
    }
}