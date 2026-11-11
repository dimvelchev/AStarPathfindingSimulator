#include <iostream>
#include <vector>
#include "Grid.h"
#include "Position.h"
#include "AStar.h"

int main()
{
    Grid grid(5, 5);

    grid.setCell(0, 1, CellType::Wall);
    

    Position start{ 0, 0 };
    Position goal{ 0, 2 };

    AStar astar;

    std::vector<Position> path = astar.findPath(
        grid,
        start,
        goal,
        HeuristicType::Euclidean
    );

    if (path.empty())
    {
        std::cout << "No path found!" << std::endl;
    }
    else
    {
        std::cout << "Path found!" << std::endl;
        std::cout << "Path length: " << path.size() - 1 << " steps\n";

        std::cout << "Path: ";

        for (const Position& pos : path)
        {
            std::cout << "(" << pos.row << ", " << pos.col << ") ";
        }

        std::cout << std::endl;
    }

    return 0;
}