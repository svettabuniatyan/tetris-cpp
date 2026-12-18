#include "gameLogic.h"
#include <random>

Piece randomPiece()
{
    static std::mt19937 generator{
        std::random_device{}()};

    std::uniform_int_distribution<int> distribution(0, 6);
    int number = distribution(generator);

    return Piece(static_cast<PieceType>(number));
}

bool isValid(const Board &board, const Piece &piece)
{
    for (int row = 0; row < 4; ++row)
    {
        for (int col = 0; col < 4; ++col)
        {
            if (!piece.cell(row, col))
            {
                continue;
            }

            int boardrow = piece.getY() + row;
            int boardcol = piece.getX() + col;

            if (boardrow < 0 || boardrow >= Board::kHeight ||
                boardcol < 0 || boardcol >= Board::kWidth)
            {
                return false;
            }

            if (board.cell(boardrow, boardcol) != 0)
            {
                return false;
            }
        }
    }

    return true;
}

void lockPiece(Board &board, const Piece &piece)
{
    for (int row = 0; row < 4; ++row)
    {
        for (int col = 0; col < 4; ++col)
        {
            if (!piece.cell(row, col))
            {
                continue;
            }

            int boardrow = piece.getY() + row;
            int boardcol = piece.getX() + col;

            board.setCell(boardrow, boardcol, 1);
        }
    }
}

bool tryMove(const Board &board, Piece &piece, int dx, int dy)
{
    Piece moved = piece;
    moved.move(dx, dy);

    if (!isValid(board, moved))
    {
        return false;
    }

    piece = moved;
    return true;
}

bool tryRotate(const Board &board, Piece &piece)
{
    Piece rotated = piece;
    rotated.rotateClockwise();

    const int offsets[] = {0, -1, 1, -2, 2};

    for (int dx : offsets)
    {
        Piece candidate = rotated;
        candidate.move(dx, 0);

        if (isValid(board, candidate))
        {
            piece = candidate;
            return true;
        }
    }

    return false;
}