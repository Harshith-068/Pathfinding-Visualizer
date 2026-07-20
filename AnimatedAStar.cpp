#include "AnimatedAStar.h"

#include <cmath>
#include <algorithm>



AnimatedAStar::AnimatedAStar(
    Grid& g,
    Node* start,
    Node* target
)
: grid(g)
{

    end = target;

    finished = false;


    start->gCost = 0;

    start->hCost = heuristic(start,end);

    start->fCost =
        start->gCost + start->hCost;


    open.push(start);

    visitedCount=0;

}

float AnimatedAStar::heuristic(Node* a,Node* b)
{
    return abs(a->row - b->row)
         +
           abs(a->col - b->col);
}

void AnimatedAStar::step()
{

    if(open.empty())
    {
        finished = true;
        return;
    }


    Node* current = open.top();

    open.pop();


    if(current->visited)
        return;


    current->visited = true;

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

        if(neighbor->wall)
            continue;



        float newG = current->gCost + neighbor->weight;



        if(newG < neighbor->gCost)
        {

            neighbor->parent = current;


            neighbor->gCost = newG;


            neighbor->hCost =
                heuristic(
                    neighbor,
                    end
                );


            neighbor->fCost =
                neighbor->gCost +
                neighbor->hCost;


            open.push(neighbor);

        }

    }

}

bool AnimatedAStar::isFinished()
{
    return finished;
}

std::vector<Node*> AnimatedAStar::getPath()
{
    std::vector<Node*> path;


    Node* current = end;


    while(current != nullptr)
    {
        path.push_back(current);

        current=current->parent;
    }


    reverse(
        path.begin(),
        path.end()
    );


    return path;
}

int AnimatedAStar::getVisitedCount()
{
    return visitedCount;
}