#ifndef ANIMATED_BFS_H
#define ANIMATED_BFS_H

#include "Grid.h"
#include <queue>
#include <vector>
#include "Algorithm.h"

class AnimatedBFS : public Algorithm
{

private:

    Grid& grid;

    std::queue<Node*> queue;

    Node* end;


    bool finished;

    int visitedCount;

public:

    std::vector<Node*> visited;


    AnimatedBFS(
        Grid& g,
        Node* start,
        Node* target
    );


    void step();


    bool isFinished();

    int getVisitedCount() override;

    std::vector<Node*> getPath() override;

};


#endif