#pragma once
#include <vector>
#include "Position.h"
enum class CellType
{
	Empty,
	Wall
};
class Grid
{
private:
	int rows;
	int cols;
	std::vector<std::vector<CellType>> cells;
public:
	Grid(int rows, int cols);

	bool isInside(int row, int col) const;

	bool setCell(int row, int col, CellType type);

	CellType getCell(int row, int col) const;

	std::vector<Position> getNeighbors(
		Position pos,
		bool allowDiagonal = false
	) const;
};
