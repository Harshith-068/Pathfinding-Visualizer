#include "Renderer.h"


Renderer::Renderer(int size)
{
    cellSize = size;
}



void Renderer::draw(
    sf::RenderWindow& window,
    Grid& grid
)
{

    for(int i = 0; i < grid.nodes.size(); i++)
    {

        for(int j = 0; j < grid.nodes[i].size(); j++)
        {

            sf::RectangleShape cell(
                sf::Vector2f(cellSize-1, cellSize-1)
            );


            cell.setOutlineThickness(1.f);
            cell.setOutlineColor(sf::Color(180, 180, 180));

            cell.setPosition(
                sf::Vector2f(j * cellSize, i * cellSize + 80)
            );


            Node& node = grid.nodes[i][j];


            // Default
            cell.setFillColor(sf::Color::White);


            if(node.wall)
            {
                cell.setFillColor(sf::Color(40,40,40));
            }

            else if(node.start)
            {
                cell.setFillColor(sf::Color::Green);
            }

            else if(node.end)
            {
                cell.setFillColor(sf::Color::Red);
            }

            else if(node.path)
            {
                cell.setFillColor(sf::Color::Yellow);
            }

            else if(node.explored)
            {
                cell.setFillColor(sf::Color(100,180,255));
            }

            else if(node.weight == 5)
            {
                cell.setFillColor(sf::Color(52,152,219));
            }

            else if(node.weight == 10)
            {
                cell.setFillColor(sf::Color(155,89,182));
            }

            else
            {
                cell.setFillColor(sf::Color::White);
            }

            window.draw(cell);
        }

    }

}