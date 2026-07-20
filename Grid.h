#ifndef GRID_H
#define GRID_H

#include <vector>
#include "Node.h"

using namespace std;

class Grid
{

private:

    int rows;
    int cols;

    Node* startNode;
    Node* endNode;

    void divide(
    int rowStart,
    int rowEnd,
    int colStart,
    int colEnd
);

public:
    vector<vector<Node>> nodes;

    Grid(int r, int c);

    void printGrid();


    void setStart(int r, int c);

    void setEnd(int r, int c);

    vector<Node*> getNeighbors(Node* node);

    void printPath(vector<Node*> path);

    void printVisualization(vector<Node*> visited, vector<Node*> path);

    void toggleWall(int r, int c);

    void resetSearch();

    void clearWalls();

    Node* getStart();

    Node* getEnd();

    void setWeight(int r,int c,int value);

    void generateRandomMaze();

    void generateRecursiveMaze();
};

#endif