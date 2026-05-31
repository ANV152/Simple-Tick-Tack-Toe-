#ifndef _CELL_HPP
#define _CELL_HPP
#include <SFML/Graphics.hpp>


namespace my_name{
    class Cell{
        private:
        sf::Vector2f position; 
        sf::Vector2f size;
        sf::RectangleShape  cell;
        
    public:
        Cell(sf::Vector2f position, sf::Vector2f size):
        position{position}, 
        size{size}{
            cell.setSize(size);
            cell.setPosition(position);
            cell.setFillColor(sf::Color::Transparent);
        }
        int id;
        void draw(sf::RenderWindow & window ) ;
        sf::RectangleShape get_shape();
        sf::Vector2f get_Position();
        sf::Vector2f get_Size();
        sf::Vector2f get_rightEnd();
    };
}
#endif