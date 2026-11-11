#include "AStar.h"
#include <cmath>
#include <algorithm>
#include <queue>
#include <map>
#include <stdexcept>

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
	throw std::invalid_argument("Unknown heuristic type");
}

std::vector<Position> AStar::findPath(
	const Grid& grid,
	Position start,
	Position goal,
	HeuristicType heuristic
) const
{
	if (!grid.isInside(start.row, start.col) ||
		!grid.isInside(goal.row, goal.col))
	{
		return {};
	}

	if (grid.getCell(start.row, start.col) == CellType::Wall ||
		grid.getCell(goal.row, goal.col) == CellType::Wall)
	{
		return {};
	}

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

		if (current.g > gScore.at(current.position))
		{
			continue;
		}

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
		std::vector<Position> neighbors = grid.getNeighbors(current.position);

		for (Position neighbor : neighbors)
		{
			double tentativeG = current.g + 1;

			if (gScore.find(neighbor) == gScore.end() || tentativeG < gScore.at(neighbor))
			{
				gScore[neighbor] = tentativeG;
				cameFrom[neighbor] = current.position;

				SearchNode newNode;
				newNode.position = neighbor;
				newNode.g = tentativeG;
				newNode.h = calculateHeuristic(neighbor, goal, heuristic);
				newNode.f = newNode.g + newNode.h;

				openSet.push(newNode);
			}
		}
	}
	return {};
}

