#ifndef NODE_H
#define NODE_H
#include <climits>

class Node
{
public:
    int row;
    int col;

    bool visited;
    bool wall;

    bool start;
    bool end;
    
    bool explored;
    bool path;

    float distance;

    float fCost;
    float gCost;
    float hCost;

    int weight;
    
    Node* parent;

    Node(int r, int c)
    {
        row = r;
        col = c;

        visited = false;
        wall = false;
        
        weight = 1;

        start = false;
        end = false;

        explored = false;
        path = false;

        distance = INT_MAX;

        fCost = INT_MAX;
        gCost = INT_MAX;
        hCost = 0;

        parent = nullptr;
    }
};

#endif