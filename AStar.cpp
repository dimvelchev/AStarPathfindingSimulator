#include "AStar.h"
#include <cmath>
#include <algorithm>
#include <queue>

struct SearchNode
{
	Position position;
	double g;
	double h;
	double f;
};

struct CompareNodes
{
	bool operator()(const SearchNode& a, const SearchNode& b) const
	{
		return a.f > b.f;
	}
};

double calculateHeuristic(Position current, Position goal, HeuristicType heuristic)
{
	int dRow = std::abs(current.row - goal.row);
	int dCol = std::abs(current.col - goal.col);

	switch (heuristic)
	{
	case HeuristicType::Manhattan:
		return dCol + dRow;
	case HeuristicType::Euclidean:
		return std ::sqrt(pow(dRow, 2) + pow(dCol, 2));
	case HeuristicType::Octile:
		return std::max(dRow, dCol) + (sqrt(2) - 1) * std::min(dRow, dCol);
	}
}

std::vector<Position> AStar::findPath(
	const Grid& grid,
	Position start,
	Position goal,
	HeuristicType heuristic
) const
{
	std::priority_queue<SearchNode, std::vector<SearchNode>, CompareNodes> openSet;

	SearchNode startNode;
	startNode.position = start;
	startNode.g = 0.0;
	startNode.h = calculateHeuristic(start, goal, heuristic);
	startNode.f = startNode.g + startNode.h;


	openSet.push(startNode);
}