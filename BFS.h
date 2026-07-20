#ifndef BFS_H
#define BFS_H

#include "Grid.h"
#include <vector>
#include <functional>

using namespace std;

struct BFSResult
{
    vector<Node*> visitedNodes;
    vector<Node*> path;
};


class BFS
{

public:

    static BFSResult findPath(Grid& grid, Node* start, Node* end,
        function<void(vector<Node*>)> visualize
    );

};

#endif