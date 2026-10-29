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