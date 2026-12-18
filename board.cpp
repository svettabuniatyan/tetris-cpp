#include "board.h"

Board::Board()
{
    reset();
}

int Board::cell(int row, int col) const
{
    if (row < 0 || row >= kHeight ||
        col < 0 || col >= kWidth)
    {
        return 0;
    }

    return grid_[row][col];
}

void Board::reset()
{
    for (int row = 0; row < kHeight; ++row)
    {
        for (int col = 0; col < kWidth; ++col)
        {
            grid_[row][col] = 0;
        }
    }
}

void Board::setCell(int row, int col, int value)
{
    if (row < 0 || row >= kHeight ||
        col < 0 || col >= kWidth)
    {
        return;
    }

    grid_[row][col] = value;
}

int Board::clearLines()
{
    int cleared = 0;
    int row = kHeight - 1;

    while (row >= 0)
    {
        bool full = true;

        for (int col = 0; col < kWidth; ++col)
        {
            if (grid_[row][col] == 0)
            {
                full = false;
                break;
            }
        }

        if (full)
        {
            for (int r = row; r > 0; --r)
            {
                for (int col = 0; col < kWidth; ++col)
                {
                    grid_[r][col] = grid_[r - 1][col];
                }
            }

            for (int col = 0; col < kWidth; ++col)
            {
                grid_[0][col] = 0;
            }

            ++cleared;
        }
        else
        {
            --row;
        }
    }

    return cleared;
}