#include "piece.h"

Piece::Piece(PieceType newType)
{
    x = 0;
    y = 0;

    size = 3;

    if (newType == PieceType::I)
    {
        size = 4;
    }
    else if (newType == PieceType::O)
    {
        size = 2;
    }

    switch (newType)
    {
    case PieceType::I:
        shape[1][0] = true;
        shape[1][1] = true;
        shape[1][2] = true;
        shape[1][3] = true;
        break;

    case PieceType::O:
        shape[0][0] = true;
        shape[0][1] = true;
        shape[1][0] = true;
        shape[1][1] = true;
        break;

    case PieceType::T:
        shape[0][1] = true;
        shape[1][0] = true;
        shape[1][1] = true;
        shape[1][2] = true;
        break;

    case PieceType::S:
        shape[0][1] = true;
        shape[0][2] = true;
        shape[1][0] = true;
        shape[1][1] = true;
        break;

    case PieceType::Z:
        shape[0][0] = true;
        shape[0][1] = true;
        shape[1][1] = true;
        shape[1][2] = true;
        break;

    case PieceType::J:
        shape[0][0] = true;
        shape[1][0] = true;
        shape[1][1] = true;
        shape[1][2] = true;
        break;

    case PieceType::L:
        shape[0][2] = true;
        shape[1][0] = true;
        shape[1][1] = true;
        shape[1][2] = true;
        break;
    }
}

void Piece::setPosition(int newX, int newY)
{
    x = newX;
    y = newY;
}

void Piece::move(int dx, int dy)
{
    x += dx;
    y += dy;
}

int Piece::getX() const
{
    return x;
}

int Piece::getY() const
{
    return y;
}

int Piece::getSize() const
{
    return size;
}

bool Piece::cell(int row, int col) const
{
    if (row < 0 || row >= 4 ||
        col < 0 || col >= 4)
    {
        return false;
    }

    return shape[row][col];
}

bool Piece::occupies(int row, int col) const
{
    int localrow = row - y;
    int localcol = col - x;

    return cell(localrow, localcol);
}

void Piece::rotateClockwise()
{
    bool rotated[4][4] = {};

    for (int row = 0; row < size; ++row)
    {
        for (int col = 0; col < size; ++col)
        {
            rotated[col][size - 1 - row] = shape[row][col];
        }
    }

    for (int row = 0; row < 4; ++row)
    {
        for (int col = 0; col < 4; ++col)
        {
            shape[row][col] = rotated[row][col];
        }
    }
}