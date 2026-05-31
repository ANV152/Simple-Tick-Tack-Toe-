#include "Cell.hpp"


namespace my_name{
    void Cell::draw(sf::RenderWindow & window ) {
        
        
        window.draw(cell);
    }
    sf::RectangleShape Cell::get_shape(){
        return cell;
    }
    sf::Vector2f Cell::get_Position(){
        return(position);
    }
    sf::Vector2f Cell::get_Size(){
        return size;
    }
    sf::Vector2f Cell::get_rightEnd(){
        sf::Vector2f len;
        len.x = position.x + size.x;
        len.y = position.y + size.y;
        return(len);
    }
}