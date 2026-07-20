#include "AnimatedBFS.h"
#include <algorithm>


AnimatedBFS::AnimatedBFS(
    Grid& g,
    Node* start,
    Node* target
)
    : grid(g)
{
    end = target;

    finished = false;


    start->visited = true;

    visitedCount = 0;

    queue.push(start);
}



void AnimatedBFS::step()
{

    if(queue.empty())
    {
        finished = true;
        return;
    }


    Node* current = queue.front();

    queue.pop();


    current->explored = true;

    visited.push_back(current);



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


        queue.push(neighbor);

    }
    visitedCount++;
}



bool AnimatedBFS::isFinished()
{
    return finished;
}




std::vector<Node*> AnimatedBFS::getPath()
{

    std::vector<Node*> path;


    Node* current = end;


    while(current != nullptr)
    {

        path.push_back(current);

        current = current->parent;

    }


    reverse(
        path.begin(),
        path.end()
    );


    return path;

}

int AnimatedBFS::getVisitedCount()
{
    return visitedCount;
}