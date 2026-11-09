#include "AStar.h"
#include <cmath>
#include <algorithm>
#include <queue>
#include <map>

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
	std::map <Position, Position> cameFrom;
	std::map<Position, double> gScore;

	gScore[start] = 0.0;

	SearchNode startNode;
	startNode.position = start;
	startNode.g = 0.0;
	startNode.h = calculateHeuristic(start, goal, heuristic);
	startNode.f = startNode.g + startNode.h;


	openSet.push(startNode);
	while (!openSet.empty())
	{
		SearchNode current = openSet.top();
		openSet.pop();

		if (current.position == goal)
		{
			std::vector<Position> path;
			Position step = goal;

			while (!(step == start))
			{
				path.push_back(step);
				step = cameFrom.at(step);
			}

			path.push_back(start);
			std::reverse(path.begin(), path.end());
			return path;
		}
		// тук ти трябва вектора до който стигнахме разбери как работи преди да го направиш
	}
	return {};
}

