#include "AnimatedDFS.h"

#include <algorithm>

AnimatedDFS::AnimatedDFS(
    Grid& g,
    Node* start,
    Node* target
)
    : grid(g)
{
    end = target;

    finished = false;

    start->visited = true;

    visitedCount=0;

    stack.push(start);
}

void AnimatedDFS::step()
{

    if(stack.empty())
    {
        finished = true;
        return;
    }


    Node* current = stack.top();

    stack.pop();


    current->explored = true;
    visitedCount++;

    if(current == end)
    {
        finished = true;
        return;
    }


    for(Node* neighbor :
        grid.getNeighbors(current))
    {

        if(neighbor->visited ||
           neighbor->wall)
            continue;


        neighbor->visited = true;

        neighbor->parent = current;

        stack.push(neighbor);
    }

}

std::vector<Node*> AnimatedDFS::getPath()
{

    std::vector<Node*> path;

    Node* current = end;

    while(current != nullptr)
    {
        path.push_back(current);

        current = current->parent;
    }

    reverse(path.begin(), path.end());

    return path;
}

bool AnimatedDFS::isFinished()
{
    return finished;
}

int AnimatedDFS::getVisitedCount()
{
    return visitedCount;
}