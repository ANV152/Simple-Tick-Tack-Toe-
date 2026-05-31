#include "wall.hpp"


namespace my_name{
    void Wall::draw(sf::RenderWindow & window ) {
        sf::RectangleShape wall(length);
        wall.setPosition(position);
        
        wall.setFillColor(sf::Color::Red);
        window.draw(wall);
    }
    void Wall::move(sf::Vector2f direction)
    {
        position += direction;
    }
    sf::Vector2f Wall::get_Position(){
        return(position);
    }
    sf::Vector2f Wall::get_rightPos(){
        sf::Vector2f len;
        len.x = position.x + length.x;
        len.y = position.y + length.y;
        return(len);
    }
}