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

std::vector<Position> Grid::getNeighbors(
    Position pos,
    bool allowDiagonal
) const
{
    std::vector<Position> neighbors;
    const int dRow[8] = { -1, 1, 0, 0, -1, -1, 1, 1 };
    const int dCol[8] = { 0, 0, -1, 1, -1, 1, -1, 1 };

    int directions;
    if (allowDiagonal == true)
    {
       directions = 8;
    }
    else
    {
        directions = 4;
    }

    for (int i = 0; i < directions; i++)
    {
        int newRow = pos.row + dRow[i];
        int newCol = pos.col + dCol[i];

        if (!isInside(newRow, newCol)|| getCell(newRow, newCol) == CellType::Wall )
        {
            continue;
        }
        if (i >= 4)
        {
            if (getCell(pos.row + dRow[i], pos.col) == CellType::Wall || getCell(pos.row, pos.col + dCol[i]) == CellType::Wall)
            {
                continue;
            }
        }
        neighbors.push_back(Position{newRow, newCol});
        
    }

    return neighbors;
}