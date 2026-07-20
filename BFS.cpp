#include "BFS.h"
#include <queue>
#include <algorithm>
#include <chrono>
#include <thread>

BFSResult BFS::findPath(Grid& grid, Node* start, Node* end,function<void(vector<Node*>)> visualize)
{

    BFSResult result;

    queue<Node*> q;

    start->visited = true;

    q.push(start);

    while(!q.empty())
    {

        Node* current = q.front();

        q.pop();

        // Store exploration order
        result.visitedNodes.push_back(current);

        visualize(result.visitedNodes);

        if(current == end)
        {
            break;
        }

        vector<Node*> neighbors = grid.getNeighbors(current);


        for(Node* neighbor : neighbors)
        {

            if(neighbor->visited || neighbor->wall)
                continue;

            neighbor->visited = true;

            neighbor->parent = current;

            q.push(neighbor);

        }

    }

    // Build shortest path

    if(end->visited)
    {

        Node* current = end;

        while(current != nullptr)
        {
            result.path.push_back(current);

            current = current->parent;
        }

        reverse(result.path.begin(), result.path.end());

    }

    return result;
}