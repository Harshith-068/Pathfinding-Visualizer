#ifndef ANIMATED_DIJKSTRA_H
#define ANIMATED_DIJKSTRA_H


#include "Algorithm.h"
#include "Grid.h"

#include <queue>
#include <vector>


class AnimatedDijkstra : public Algorithm
{

private:

    Grid& grid;

    Node* end;


    struct Compare
    {
        bool operator()(Node* a, Node* b)
        {
            return a->distance > b->distance;
        }
    };


    std::priority_queue<
        Node*,
        std::vector<Node*>,
        Compare
    > pq;

    int visitedCount;

    bool finished;


public:

    AnimatedDijkstra(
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