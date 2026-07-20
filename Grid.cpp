#include "Grid.h"
#include <iostream>
#include <climits>
#include <cstdlib>
#include <ctime>

Grid::Grid(int r, int c)
{
    rows = r;
    cols = c;


    for(int i = 0; i < rows; i++)
    {
        vector<Node> row;


        for(int j = 0; j < cols; j++)
        {
            row.push_back(Node(i,j));
        }


        nodes.push_back(row);
    }

    startNode = nullptr;
    endNode = nullptr;

}



void Grid::setStart(int r,int c)
{

    if(startNode != nullptr)
    {
        startNode->start = false;
    }


    startNode = &nodes[r][c];


    startNode->start = true;
}



void Grid::setEnd(int r,int c)
{

    if(endNode != nullptr)
    {
        endNode->end = false;
    }


    endNode = &nodes[r][c];


    endNode->end = true;
}



void Grid::printGrid()
{

    for(int i = 0; i < rows; i++)
    {

        for(int j = 0; j < cols; j++)
        {

            if(nodes[i][j].start)
                cout<<"S ";

            else if(nodes[i][j].end)
                cout<<"E ";

            else if(nodes[i][j].wall)
                cout<<"# ";

            else
                cout<<". ";

        }

        cout<<endl;
    }

}



vector<Node*> Grid::getNeighbors(Node* node)
{

    vector<Node*> neighbors;


    int r = node->row;
    int c = node->col;



    // UP
    if(r > 0)
        neighbors.push_back(&nodes[r-1][c]);


    // DOWN
    if(r < rows-1)
        neighbors.push_back(&nodes[r+1][c]);


    // LEFT
    if(c > 0)
        neighbors.push_back(&nodes[r][c-1]);


    // RIGHT
    if(c < cols-1)
        neighbors.push_back(&nodes[r][c+1]);



    return neighbors;
}

void Grid::printPath(vector<Node*> path)
{

    vector<vector<char>> display(rows, vector<char>(cols,'.'));


    for(Node* node : path)
    {
        display[node->row][node->col] = '*';
    }


    for(int i=0;i<rows;i++)
    {
        for(int j=0;j<cols;j++)
        {

            if(nodes[i][j].start)
                cout<<"S ";

            else if(nodes[i][j].end)
                cout<<"E ";

            else if(nodes[i][j].wall)
                cout<<"# ";

            else
                cout<<display[i][j]<<" ";

        }

        cout<<endl;
    }

}


void Grid::printVisualization(vector<Node*> visited, vector<Node*> path)
{

    vector<vector<char>> display(rows, vector<char>(cols,'.'));

    // Mark BFS exploration
    for(Node* node : visited)
    {
        display[node->row][node->col] = 'v';
    }


    // Mark shortest path
    for(Node* node : path)
    {
        display[node->row][node->col] = '*';
    }


    for(int i=0;i<rows;i++)
    {

        for(int j=0;j<cols;j++)
        {

            if(nodes[i][j].start)
                cout<<"S ";

            else if(nodes[i][j].end)
                cout<<"E ";

            else if(nodes[i][j].wall)
                cout<<"# ";

            else
                cout<<display[i][j]<<" ";

        }

        cout<<endl;
    }

}

void Grid::toggleWall(int r,int c)
{
    if(nodes[r][c].start || nodes[r][c].end)
        return;


    nodes[r][c].wall = !nodes[r][c].wall;
}

void Grid::resetSearch()
{
    for(auto& row : nodes)
    {
        for(auto& node : row)
        {
            node.visited = false;
            node.parent = nullptr;

            node.explored = false;
            node.path = false;

            node.distance = INT_MAX;

            node.fCost = INT_MAX;
            node.gCost = INT_MAX;
            node.hCost = 0;
        }
    }
}

void Grid::clearWalls()
{
    for(auto& row : nodes)
    {
        for(auto& node : row)
        {
            node.wall = false;
            node.weight = 1;
        }
    }
}

Node* Grid::getStart()
{
    return startNode;
}


Node* Grid::getEnd()
{
    return endNode;
}

void Grid::setWeight(int r,int c,int value)
{
    nodes[r][c].weight = value;
}

void Grid::generateRandomMaze()
{

    srand(time(nullptr));


    for(auto& row : nodes)
    {
        for(auto& node : row)
        {

            if(node.start || node.end)
            {
                continue;
            }


            node.wall = false;

            node.weight = 1;


            int chance = rand() % 100;


            if(chance < 30)
            {
                node.wall = true;
            }

        }
    }

}

void Grid::generateRecursiveMaze()
{

    srand(time(nullptr));


    for(auto& row : nodes)
    {
        for(auto& node : row)
        {
            node.wall = false;
            node.weight = 1;
        }
    }


    divide(
        0,
        rows-1,
        0,
        cols-1
    );

}

void Grid::divide(
    int rowStart,
    int rowEnd,
    int colStart,
    int colEnd
)
{

    if(rowEnd-rowStart < 2 ||
       colEnd-colStart < 2)
    {
        return;
    }


    bool horizontal =
        (rowEnd-rowStart >
         colEnd-colStart);


    if(horizontal)
    {

        int wallRow =
            rowStart + 1 +
            rand() %
            (rowEnd-rowStart-1);


        int passage =
            colStart +
            rand() %
            (colEnd-colStart+1);



        for(int col=colStart;
            col<=colEnd;
            col++)
        {

            if(col != passage)
            {

                if(&nodes[wallRow][col] != startNode &&
                   &nodes[wallRow][col] != endNode)
                {
                    nodes[wallRow][col].wall=true;
                }

            }
        }


        divide(
            rowStart,
            wallRow-1,
            colStart,
            colEnd
        );


        divide(
            wallRow+1,
            rowEnd,
            colStart,
            colEnd
        );

    }

    else
    {

        int wallCol =
            colStart + 1 +
            rand() %
            (colEnd-colStart-1);


        int passage =
            rowStart +
            rand() %
            (rowEnd-rowStart+1);



        for(int row=rowStart;
            row<=rowEnd;
            row++)
        {

            if(row != passage)
            {

                if(&nodes[row][wallCol] != startNode &&
                   &nodes[row][wallCol] != endNode)
                {
                    nodes[row][wallCol].wall=true;
                }

            }

        }


        divide(
            rowStart,
            rowEnd,
            colStart,
            wallCol-1
        );


        divide(
            rowStart,
            rowEnd,
            wallCol+1,
            colEnd
        );

    }

}