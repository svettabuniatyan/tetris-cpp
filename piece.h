#pragma once

enum class PieceType
{
    I,
    O,
    T,
    S,
    Z,
    J,
    L
};

class Piece
{
public:
    Piece(PieceType newType = PieceType::O);

    void setPosition(int newX, int newY);
    void move(int dx, int dy);

    int getX() const;
    int getY() const;
    int getSize() const;

    bool cell(int row, int col) const;
    bool occupies(int row, int col) const;

    void rotateClockwise();

private:
    int x;
    int y;
    int size;

    bool shape[4][4] = {};
};