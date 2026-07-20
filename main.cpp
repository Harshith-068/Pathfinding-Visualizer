#include <SFML/Graphics.hpp>
#include <iostream>
#include "Grid.h"
#include "Renderer.h"
#include "AnimatedBFS.h"
#include "AnimatedDFS.h"
#include "Algorithm.h"
#include "AnimatedDijkstra.h"
#include "AnimatedAStar.h"
#include "MazeGenerator.h"

int main()
{

    int rows = 30;
    int cols = 30;

    int cellSize = 25;

    int exploredNodes = 0;
    int pathLength = 0;

    int topBar = 80;

    float speed = 0.05f;
    sf::Clock algorithmclock;
    sf::Clock mazeClock;

    Algorithm* algorithm = nullptr;
    MazeGenerator* maze = nullptr;

    bool pathDrawn = false;
    bool draggingStart = false;
    bool draggingEnd = false;

    bool weight5Mode = false;
    bool weight10Mode = false;

    enum class AlgorithmType
    {
        BFS,
        DFS,
        DIJKSTRA,
        ASTAR
    };


    AlgorithmType selectedAlgorithm = AlgorithmType::BFS;


    sf::RenderWindow window(
        sf::VideoMode(
            sf::Vector2u(
                cols*cellSize,
                rows*cellSize + topBar
            )
        ),
        "Pathfinding Visualizer"
    );

    sf::Font font;

    if(!font.openFromFile("assets/arial.ttf"))
    {
        std::cout<<"Font loading failed\n";
    }


    Grid grid(rows,cols);


    grid.setStart(0,0);

    grid.setEnd(
        rows-1,
        cols-1
    );

    Renderer renderer(cellSize);

    //writing text
    sf::Text info(font);

    info.setCharacterSize(18);

    info.setFillColor(sf::Color::White);

    info.setPosition({20.f,20.f});

    //adding names
    std::string algorithmName = "BFS";

    while(window.isOpen())
    {
        //Event handeler
        while(auto event = window.pollEvent())
        {

            if(event->is<sf::Event::Closed>())
        window.close();


            if(auto mouse = event->getIf<sf::Event::MouseButtonPressed>())
            {
                int col = mouse->position.x / cellSize;
                int row = (mouse->position.y - 80) / cellSize;


                if(row >= 0 && row < rows &&
                col >= 0 && col < cols)
                {

                    Node* clicked = &grid.nodes[row][col];


                    if(clicked == grid.getStart())
                    {
                        draggingStart = true;
                    }


                    if(clicked == grid.getEnd())
                    {
                        draggingEnd = true;
                    }
                }
            }

            if(event->is<sf::Event::MouseButtonReleased>())
            {
                draggingStart = false;
                draggingEnd = false;
            }
            
            //key handler
            if(auto key = event->getIf<sf::Event::KeyPressed>())
            {

                // if(key->scancode ==
                // sf::Keyboard::Scan::Space)
                // {

                //     // BFS will run here
                //     bfs = new AnimatedBFS(
                //         grid,
                //         &grid.nodes[0][0],
                //         &grid.nodes[rows-1][cols-1]
                //     );

                // }
                if(key->scancode == sf::Keyboard::Scan::W)
                {
                    weight5Mode = true;
                    weight10Mode = false;
                }


                if(key->scancode == sf::Keyboard::Scan::Q)
                {
                    weight10Mode = true;
                    weight5Mode = false;
                }

                if(key->scancode == sf::Keyboard::Scan::Num1)
                {
                    selectedAlgorithm = AlgorithmType::BFS;

                    std::cout<<"Selected BFS\n";
                    algorithmName = "BFS";
                }

                if(key->scancode == sf::Keyboard::Scan::Num2)
                {
                    selectedAlgorithm = AlgorithmType::DFS;

                    std::cout<<"Selected DFS\n";
                    algorithmName = "DFS";
                }

                if(key->scancode == sf::Keyboard::Scan::Num3)
                {
                    selectedAlgorithm = AlgorithmType::DIJKSTRA;

                    std::cout<<"Selected Dijkstra\n";
                    algorithmName = "DIJKSTRA";
                }

                if(key->scancode == sf::Keyboard::Scan::Num4)
                {
                    selectedAlgorithm = AlgorithmType::ASTAR;

                    std::cout<<"Selected A*\n";
                    algorithmName = "A*";
                }

                //space
                if(key->scancode == sf::Keyboard::Scan::Space)
                {

                    grid.resetSearch();


                    delete algorithm;


                    if(selectedAlgorithm == AlgorithmType::BFS)
                    {
                        algorithm = new AnimatedBFS(
                                        grid,
                                        grid.getStart(),
                                        grid.getEnd()
                                    );
                    }


                    else if(selectedAlgorithm == AlgorithmType::DFS)
                    {
                        algorithm = new AnimatedDFS(
                            grid,
                            grid.getStart(),
                            grid.getEnd()
                        );
                    }

                    else if(selectedAlgorithm == AlgorithmType::DIJKSTRA)
                    {
                        algorithm = new AnimatedDijkstra(
                            grid,
                            grid.getStart(),
                            grid.getEnd()
                        );
                    }

                    else if(selectedAlgorithm == AlgorithmType::ASTAR)
                    {
                        algorithm = new AnimatedAStar(
                            grid,
                            grid.getStart(),
                            grid.getEnd()
                        );
                    }

                    pathDrawn = false;

                    pathLength = 0;

                    exploredNodes = 0;
                }

                if(key->scancode == sf::Keyboard::Scan::R)
                {
                    grid.resetSearch();

                    delete algorithm;

                    algorithm = nullptr;

                    pathDrawn = false;

                    pathLength = 0;

                    exploredNodes = 0;

                }

                if(key->scancode == sf::Keyboard::Scan::C)
                {
                    grid.clearWalls();

                    grid.resetSearch();

                    delete algorithm;
                    algorithm=nullptr;

                    delete maze;
                    maze=nullptr;

                    pathDrawn=false;
                    pathLength=0;
                }

                // if(key->scancode == sf::Keyboard::Scan::P)
                // {
                //     sf::Texture texture(
                //         window.getSize()
                //     );

                //     texture.update(window);

                //     sf::Image screenshot =
                //         texture.copyToImage();

                //     screenshot.saveToFile(
                //         "screenshot.png"
                //     );
                // }

                if(key->scancode == sf::Keyboard::Scan::M)
                {

                    grid.generateRandomMaze();


                    grid.resetSearch();


                    delete algorithm;

                    algorithm = nullptr;


                    pathDrawn = false;

                    pathLength = 0;

                }

                if(key->scancode == sf::Keyboard::Scan::N)
                {
                    delete maze;

                    maze = new MazeGenerator(grid);

                    grid.resetSearch();

                    delete algorithm;

                    algorithm=nullptr;

                    pathDrawn=false;

                    pathLength=0;
                }

                if(key->scancode == sf::Keyboard::Scan::Up)
                {
                    speed -= 0.01f;

                    if(speed < 0.01f)
                        speed = 0.01f;

                    std::cout<<"Speed increased\n";
                }


                if(key->scancode == sf::Keyboard::Scan::Down)
                {
                    speed += 0.01f;

                    std::cout<<"Speed decreased\n";
                }
            }

            if(event->is<sf::Event::KeyReleased>())
            {
                weight5Mode = false;
                weight10Mode = false;
            }
        }

        //wall drawing code
        if(sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)&& !draggingStart && !draggingEnd)
        {
            sf::Vector2i pos = sf::Mouse::getPosition(window);

            int col = pos.x / cellSize;
            int row = (pos.y - 80) / cellSize;

            if(row >= 0 && row < rows &&
            col >= 0 && col < cols)
            {
                if(!grid.nodes[row][col].start &&
                !grid.nodes[row][col].end)
                {
                    if(weight5Mode)
                    {
                        grid.setWeight(row,col,5);
                    }

                    else if(weight10Mode)
                    {
                        grid.setWeight(row,col,10);
                    }

                    else
                    {
                        grid.nodes[row][col].wall = true;
                    }
                }
            }
        }

        if(sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
        {
            sf::Vector2i pos = sf::Mouse::getPosition(window);

            int col = pos.x / cellSize;
            int row = (pos.y - 80) / cellSize;

            if(row >= 0 && row < rows &&
            col >= 0 && col < cols)
            {
                if(!grid.nodes[row][col].start &&
                !grid.nodes[row][col].end)
                {
                    grid.nodes[row][col].wall = false;
                }
            }
        }

        if(draggingStart || draggingEnd)
        {

            sf::Vector2i pos =
                sf::Mouse::getPosition(window);


            int col = pos.x / cellSize;
            int row = (pos.y - 80) / cellSize;

            if(row >=0 && row < rows &&
            col >=0 && col < cols)
            {

                Node* target =
                    &grid.nodes[row][col];


                if(target->wall)
                    return 0;


                if(draggingStart)
                {
                    grid.setStart(row,col);
                }


                if(draggingEnd)
                {
                    grid.setEnd(row,col);
                }


                grid.resetSearch();


                delete algorithm;

                algorithm = nullptr;


                pathDrawn = false;

                pathLength = 0;
            }
        }

        if(maze != nullptr && !maze->isFinished())
        {

            if(mazeClock.getElapsedTime()
            .asSeconds() > 0.03f)
            {

                maze->step();

                mazeClock.restart();
            }

        }

        if(algorithm != nullptr && !algorithm->isFinished())
        {
            if(algorithmclock.getElapsedTime().asSeconds() > speed)
            {
                algorithm->step();

                algorithmclock.restart();
            }
        }

        if(algorithm != nullptr && algorithm->isFinished() && !pathDrawn)
        {

            std::vector<Node*> path =
                algorithm->getPath();


            for(Node* node : path)
            {
                node->path = true;
            }


            pathLength = path.size();

            exploredNodes = algorithm->getVisitedCount();

            pathDrawn = true;
        }

        // exploredNodes = algorithm->getVisitedCount();

        //pathLength = algorithm->getPath().size();


        window.clear();


        renderer.draw(
            window,
            grid
        );

        // Update and draw information text
        info.setString(
             "1:BFS  2:DFS  3:Dijkstra  4:A*\n" +
            std::string("Algorithm: ") + algorithmName +
            "\nExplored: " + std::to_string(exploredNodes) +
            "\nPath: " + std::to_string(pathLength)
        );

        window.draw(info);

        window.display();

    }

    delete algorithm;
    algorithm = nullptr;
    return 0;
}