#ifndef MAZEGENERATOR_H
#define MAZEGENERATOR_H

#include "Grid.h"
#include <vector>


class MazeGenerator
{

private:

    Grid& grid;


    struct WallAction
    {
        int row;
        int col;
    };


    std::vector<WallAction> actions;


    bool finished;


    void divide(
        int r1,
        int r2,
        int c1,
        int c2
    );


public:

    MazeGenerator(Grid& g);


    void step();


    bool isFinished();

};


#endif