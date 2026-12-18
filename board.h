#pragma once

class Board
{
public:
    static const int kWidth = 15;
    static const int kHeight = 17;

    Board();
    int cell(int row, int col) const;
    void reset();
    void setCell(int tox, int syun, int value);
    int clearLines();

private:
    int grid_[kHeight][kWidth];
};