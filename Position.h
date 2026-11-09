#pragma once

struct Position
{
	int row;
	int col;

	bool operator ==(const Position& other)
	{
		return row == other.row && col == other.col;
	}

	bool operator <(const Position other)
	{
		if (row != other.row)
		{
			return row < other.row;
		}

		if (col != other.col)
		{
			return col < other.col;
		}
	}
};