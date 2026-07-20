#include "MazeGenerator.h"
#include <cstdlib>
#include <ctime>


MazeGenerator::MazeGenerator(Grid& g)
:
grid(g)
{

    finished=false;


    srand(time(nullptr));


    // clear grid first

    for(auto& row : grid.nodes)
    {
        for(auto& node : row)
        {
            node.wall=false;
            node.weight=1;
        }
    }


    divide(
        1,
        grid.nodes.size()-2,
        1,
        grid.nodes[0].size()-2
    );

}

void MazeGenerator::divide(
    int r1,
    int r2,
    int c1,
    int c2
)
{

    if(r2-r1 < 2 ||
       c2-c1 < 2)
    {
        return;
    }



    bool horizontal;


    if(r2-r1 > c2-c1)
    {
        horizontal=true;
    }
    else
    {
        horizontal=false;
    }



    if(horizontal)
    {

        int wallRow =
            r1 + 1 +
            rand()%(r2-r1-1);


        int gap =
            c1 +
            rand()%(c2-c1+1);



        for(int c=c1;c<=c2;c++)
        {

            if(c!=gap)
            {

                if(&grid.nodes[wallRow][c]
                    != grid.getStart()
                &&
                   &grid.nodes[wallRow][c]
                    != grid.getEnd())
                {

                    actions.push_back(
                    {
                        wallRow,
                        c
                    });

                }

            }

        }



        divide(
            r1,
            wallRow-1,
            c1,
            c2
        );


        divide(
            wallRow+1,
            r2,
            c1,
            c2
        );

    }


    else
    {

        int wallCol =
            c1 + 1 +
            rand()%(c2-c1-1);



        int gap =
            r1 +
            rand()%(r2-r1+1);



        for(int r=r1;r<=r2;r++)
        {

            if(r!=gap)
            {

                if(&grid.nodes[r][wallCol]
                    != grid.getStart()
                &&
                   &grid.nodes[r][wallCol]
                    != grid.getEnd())
                {

                    actions.push_back(
                    {
                        r,
                        wallCol
                    });

                }

            }

        }



        divide(
            r1,
            r2,
            c1,
            wallCol-1
        );


        divide(
            r1,
            r2,
            wallCol+1,
            c2
        );

    }

}

void MazeGenerator::step()
{

    if(actions.empty())
    {
        finished=true;
        return;
    }


    WallAction w =
        actions.back();


    actions.pop_back();


    grid.nodes[w.row][w.col].wall=true;

}

bool MazeGenerator::isFinished()
{
    return finished;
}