#ifndef ANIMATED_DFS_H
#define ANIMATED_DFS_H

#include "Algorithm.h"
#include "Grid.h"

#include <stack>
#include <vector>

class AnimatedDFS : public Algorithm
{

private:

    Grid& grid;

    std::stack<Node*> stack;

    Node* end;

    int visitedCount;

    bool finished;

public:

    AnimatedDFS(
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