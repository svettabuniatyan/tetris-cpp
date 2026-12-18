#include "game.h"
#include "console.h"
#include <iostream>

using std::cout;

void Game::draw() const
{
    moveCursorToTop();

    Piece ghost = piece;
    if (!gameOver)
    {
        ghost = ghostPiece();
    }

    cout << "Score: " << score
         << "  Lines: " << totalLines
         << "  Level: " << level
         << "  BEST: " << highScore << "        \n";

    cout << "Next:\n";

    for (int row = 0; row < 4; ++row)
    {
        for (int col = 0; col < 4; ++col)
            if (next.cell(row, col))
                cout << "#";
            else
                cout << " ";

        cout << "\n";
    }

    for (int row = 0; row < Board::kHeight; ++row)
    {
        cout << "|";

        for (int col = 0; col < Board::kWidth; ++col)
        {
            if (!gameOver && piece.occupies(row, col))
                cout << "#";
            else if (board.cell(row, col) != 0)
                cout << "#";
            else if (!gameOver && ghost.occupies(row, col))
                cout << ":";
            else
                cout << ".";
        }

        cout << "|\n";
    }

    cout << "+";
    for (int col = 0; col < Board::kWidth; ++col)
    {
        cout << "-";
    }
    cout << "+\n";

    if (gameOver)
    {
        cout << "GAME OVER! R - restart, Q - quit         \n";
    }
    else if (paused)
    {
        cout << "PAUSED - press P to continue             \n";
    }
    else
    {
        cout << "                                        \n";
    }

    cout << "A/D - move, S - down, W - rotate\n"
         << "P - pause, Q - quit, Space - hard drop, R - restart\n";

    cout << std::flush;
}
