
#pragma once

#include <vector>
#include "Grid.h"
#include "Position.h"

enum class HeuristicType
{
    Manhattan,
    Euclidean,
    Octile
};

struct SearchResult
{
    std::vector<Position> path;
    std::vector<Position> explored;
};

class AStar
{
public:
    std::vector<Position> findPath(
        const Grid& grid,
        Position start,
        Position goal,
        HeuristicType heuristic
    ) const;

    SearchResult findPathWithSteps(
        const Grid& grid,
        Position start,
        Position goal,
        HeuristicType heuristic
    ) const;
};
