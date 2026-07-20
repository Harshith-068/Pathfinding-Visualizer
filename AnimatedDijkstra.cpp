#include "AnimatedDijkstra.h"

#include <algorithm>


AnimatedDijkstra::AnimatedDijkstra(
    Grid& g,
    Node* start,
    Node* target
)
    : grid(g)
{

    end = target;

    finished = false;


    start->distance = 0;

    visitedCount=0;

    pq.push(start);

}

void AnimatedDijkstra::step()
{

    if(pq.empty())
    {
        finished = true;
        return;
    }


    Node* current = pq.top();

    pq.pop();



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



        float newDistance = current->distance + neighbor->weight;



        if(newDistance < neighbor->distance)
        {

            neighbor->distance = newDistance;


            neighbor->parent = current;


            pq.push(neighbor);

        }

    }

}

bool AnimatedDijkstra::isFinished()
{
    return finished;
}

std::vector<Node*> AnimatedDijkstra::getPath()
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

int AnimatedDijkstra::getVisitedCount()
{
    return visitedCount;
}