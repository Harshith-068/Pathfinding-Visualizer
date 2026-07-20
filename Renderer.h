#ifndef RENDERER_H
#define RENDERER_H

#include <SFML/Graphics.hpp>
#include "Grid.h"


class Renderer
{

private:

    int cellSize;


public:

    Renderer(int size);


    void draw(
        sf::RenderWindow& window,
        Grid& grid
    );

};

#endif