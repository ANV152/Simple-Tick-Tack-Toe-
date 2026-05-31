#ifndef _DRAWABLE_HPP
#define _DRAWABLE_HPP
#include <array>
#include <iostream>
#include <SFML/Graphics.hpp>
namespace my_name{
class Drawable
{
    public:
        virtual void draw(sf::RenderWindow & window ) = 0;
};
}
#endif