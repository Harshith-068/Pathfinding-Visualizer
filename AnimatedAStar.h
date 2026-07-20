#ifndef ANIMATED_ASTAR_H
#define ANIMATED_ASTAR_H


#include "Algorithm.h"
#include "Grid.h"

#include <queue>
#include <vector>


class AnimatedAStar : public Algorithm
{

private:

    Grid& grid;

    Node* end;


    struct Compare
    {
        bool operator()(Node* a, Node* b)
        {
            return a->fCost > b->fCost;
        }
    };


    std::priority_queue<
        Node*,
        std::vector<Node*>,
        Compare
    > open;

    int visitedCount;

    bool finished;


    float heuristic(Node* a, Node* b);


public:

    AnimatedAStar(
        Grid& g,
        Node* start,
        Node* target
    );


    void step() override;


    bool isFinished() override;

    int getVisitedCount() override;

    std::vector<Node*> getPath() override;

};


#endif