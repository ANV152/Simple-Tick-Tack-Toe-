#include <SFML/Graphics.hpp>
//#include <SFML/Graphics/RectangleShape.hpp>
#ifndef _WALL_HPP_
#define _WALL_HPP_


namespace my_name{
class Wall{
    private:
        sf::Vector2f position; 
        sf::Vector2f length;
        
    public:
        Wall(sf::Vector2f position, sf::Vector2f length):
        position{position}, 
        length{length}{}
        void draw(sf::RenderWindow & window ) ;
        void move(sf::Vector2f direction);
        sf::Vector2f get_Position();
        sf::Vector2f get_rightPos();
};
}
#endif