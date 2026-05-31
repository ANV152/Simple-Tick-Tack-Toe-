

//#include <SFML/Graphics.hpp>


#ifndef GRA_VISTA_HPP
#define GRA_VISTA_HPP
#include <SFML/Graphics.hpp>  
#include <vector>
#include <cmath>
#include <iostream>
#include <string>
#include "MyView.hpp"
#include "replayButton.hpp"
#include "wall.hpp"
#include "Cell.hpp"
// #include <SFML/Graphics/View.hpp>

//

// Forward declaration
namespace my_name 
{
class SFMLView: public MyView
{
private:
    
    float wndw_height, wndw_width;
    bool go_back = false;
    std::vector<Cell> cells;
    replayButton repButton;
    sf::RenderWindow  window{ sf::VideoMode{ 500, 500 }, "SFML window" };
    std::map<int, std::vector<int>> map_coord;
    int chosen_cell_id;

public:
    SFMLView():repButton(sf::Vector2f(250, 250)) { 
        wndw_height = window.getSize().y;
        wndw_width = window.getSize().x;
        float borderThickness = 5.0f;
        int countID = 0;
        float cellWidth = wndw_width / 3.0;
        float cellHeight = wndw_height / 3.0;
        for (int i = 0; i < 3; i++)
            {
                float y = i * cellHeight;
                for (int j = 0; j < 3; j++)
                {
                    
                    float x = j * cellWidth;
                    Cell cell(sf::Vector2f(x + borderThickness, y + borderThickness),
                    sf::Vector2f(cellWidth - 2 * borderThickness, cellHeight - 2 * borderThickness));
                    cell.id = ++countID;
                    cells.push_back(cell);
                }
                
            }
            int count = 0;
            for( int i = 0; i <= 2; i++)
            {
                for( int j = 0; j <= 2; j++)
                {
                    map_coord[++count].push_back(i);
                    map_coord[++count].push_back(j);
                }
            }
        };
    
    void drawGrid(int rows, int cols)
    {
        float cellWidth = wndw_width / cols;
        float cellHeight = wndw_height / rows;
        
        // Draw horizontal walls (gaps between rows)
        for (int i = 1; i < rows; ++i) {
            float y = i * cellHeight;
            Wall horizontalWall(sf::Vector2f(0.0, y - 5.0), sf::Vector2f(wndw_width, 5.0));

            horizontalWall.draw(window);
        }

        // Draw vertical walls (gaps between columns)
        for (int j = 1; j < cols; ++j) {
            float x = j * cellWidth;
            Wall verticalWall(sf::Vector2f(x - 5.0, 0.0), sf::Vector2f( 5.0, wndw_height));
            verticalWall.draw(window);
        }
        
        

    }

    void drawBoard(const std::vector<std::vector<char>> &board){
        int cellID = 0;
        for (const auto &row : board) {
                
                for (char cell : row) {
                    sf::Vector2f cell_position = cells[cellID].get_Position();
                    
                    sf::Vector2f cell_size_end = cells[cellID].get_rightEnd();
                    // sf::Vector2f cell_size = cells[cellID].get_size();
                    if(cell == 'x')
                    {
                        sf::VertexArray xShape(sf::Lines, 4);

                        // First line (from top-left to bottom-right)
                        xShape[0].position = cell_position;
                        xShape[1].position = cell_size_end;

                        // Second line (from top-right to bottom-left)
                        xShape[2].position = sf::Vector2f(cell_size_end.x, cell_position.y);
                        xShape[3].position = sf::Vector2f(cell_position.x, cell_size_end.y);
                        std::cout<< "Drawing an X \n" ;

                        window.draw(xShape);
                        std::cout<< "X drawn \n" ;
                    }
                    if (cell == 'o'){
                        sf::CircleShape circle;
                        circle.setRadius((cell_size_end.x - cell_position.x)/4); // Set the radius of the circle
                        circle.setPosition(cell_position.x + circle.getRadius(), cell_position.y + circle.getRadius()); // Set the position of the circle

                        // Set fill color to transparent (no filling)
                        circle.setFillColor(sf::Color::Transparent);

                        // Set outline color and thickness
                        circle.setOutlineColor(sf::Color::White);
                        circle.setOutlineThickness(2.0f);
                        window.draw(circle);
                    }
                    
                    cellID++;
                }
                            
            }
    }

    void displayBoard(const std::vector<std::vector<char>> &board)  override
    {
            go_back = false;
        
                            
            window.clear();
            drawGrid(3,3);
            
            drawBoard(board);
            window.display();

            sf::sleep( sf::milliseconds( 20 ));
            
        
    }

    void displayGameOver(const std::vector<std::vector<char>> &board, char who)  override
    {
        
            sf::Texture texture;
            if(!texture.loadFromFile("replayIcon.png")){
                std::cout << "didnt load\n";
            }
            repButton.setTexture(texture);
            window.clear();
            drawGrid(3,3);
            drawBoard(board);
             sf::Font font;
            if (!font.loadFromFile("comic.ttf")) {
                // Handle font loading error
                std::cout << "Comic.tff was not found \n";
            }
            // auto roundedRectangle = RoundedRectangle(100.0, 100.0, 100.0, 100.0, 5.0 , sf::Color::Blue, 2.0, sf::Color::Green);
            sf::Color rect_color = sf::Color::White;
    
            // Set alpha channel to 128 (semi-transparent)
            rect_color.a = 200;
            float rectwidth = wndw_width/2.0f;
            float rectheight = wndw_height/1.5f;
            sf::RectangleShape winnerBoard(sf::Vector2f(rectwidth, rectheight ));
            winnerBoard.setPosition(sf::Vector2f(wndw_width/4.0f, (wndw_height/4.0f) -50 ));
            
           
            sf::Text text;
            text.setFont(font);
            text.setString(" Hey! Players! \n The winner is '" + std::string(1, who) + "'");
            text.setCharacterSize(24); // Set the font size
            float textX = winnerBoard.getPosition().x + (rectwidth - text.getGlobalBounds().width) / 2.0f;
            float textY = winnerBoard.getPosition().y + (rectheight - text.getGlobalBounds().height) / 3.0f;
            
            text.setPosition(textX, textY);
            text.setFillColor(sf::Color::Black);

            sf::Text text2;
            text2.setFont(font);
            text2.setString(" Play \n again!");
             text.setCharacterSize(18); 
            text2.setPosition(text.getPosition().x , text.getPosition().y + text.getGlobalBounds().height + 50.0f);
            text2.setFillColor(sf::Color::Black);

            winnerBoard.setFillColor(rect_color);
             
            window.draw(winnerBoard);
            window.draw(text);
            window.draw(text2);
            repButton.draw(window);
            

            window.display();

            sf::sleep( sf::milliseconds( 20 ));
            
            
        
    }
    
    bool isWindowOpen(){
        return window.isOpen();
    }
    sf::RenderWindow & getWindow(){
        return window;
    }
};

} // namespace my_name

#endif
