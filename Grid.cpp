#include "Grid.h"

Grid::Grid(int rows, int cols) : rows(rows), cols(cols),cells(rows, std::vector<CellType>(cols, CellType::Empty)) {}

bool Grid::isInside(int row, int col) const
{
    return row >= 0 && row < rows &&
        col >= 0 && col < cols;
}

bool Grid::setCell(int row, int col, CellType type)
{
    if (!isInside(row, col))
    {
        return false;
    }
    else
    {
        cells[row][col] = type;
        return true;
    }
}

CellType Grid::getCell(int row, int col) const
{
    return cells[row][col];
}

std::vector<Position> Grid::getNeighbors(Position pos) const
{
    std::vector<Position> neighbors;
    const int dRow[4] = { -1, 1, 0, 0 };
    const int dCol[4] = { 0, 0, -1, 1 };

    for (int i = 0; i < 4; i++)
    {
        int newRow = pos.row + dRow[i];
        int newCol = pos.col + dCol[i];

        if (!isInside(newRow, newCol) == false || getCell(newRow, newCol) == CellType::Wall )
        {
            continue;
        }
        else
        {
            neighbors.push_back(Position{newRow, newCol});
        }
    }

    return neighbors;
}