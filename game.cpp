#include "game.h"
#include "gameLogic.h"
#include "input.h"

#include <iostream>
#include <fstream>

using std::cout;

Game::Game()
    : piece(randomPiece()),
      next(randomPiece()),
      running(true),
      gameOver(false),
      score(0),
      totalLines(0),
      level(1),
      paused(false),
      highScore(0)
{
    piece.setPosition((Board::kWidth - piece.getSize()) / 2, 0);

    highScore = loadHighScore();
}

bool Game::handleInput(Key key)
{
    if (key == Key::Quit)
    {
        running = false;
        return false;
    }

    if (key == Key::Restart)
    {
        restart();
        return true;
    }

    if (gameOver)
    {
        return false;
    }

    if (key == Key::Pause)
    {
        paused = !paused;
        return true;
    }

    if (paused)
    {
        return false;
    }

    switch (key)
    {
    case Key::Left:
        return tryMove(board, piece, -1, 0);

    case Key::Right:
        return tryMove(board, piece, 1, 0);

    case Key::Down:
        return tryMove(board, piece, 0, 1);

    case Key::Rotate:
        return tryRotate(board, piece);

    case Key::HardDrop:
        while (tryMove(board, piece, 0, 1))
        {
        }

        lockCurrent();
        return true;

    default:
        return false;
    }
}

void Game::tick()
{
    if (!running || paused || gameOver)
    {
        return;
    }
    if (!tryMove(board, piece, 0, 1))
    {
        lockCurrent();
    }
}

void Game::lockCurrent()
{
    lockPiece(board, piece);
    addScore(board.clearLines());
    spawnNext();
}

void Game::spawnNext()
{
    piece = next;
    piece.setPosition((Board::kWidth - piece.getSize()) / 2, 0);

    next = randomPiece();

    if (!isValid(board, piece))
    {
        gameOver = true;
    }
}

void Game::addScore(int cleared)
{
    const int points[5] = {0, 100, 300, 500, 800};

    score += points[cleared];
    totalLines += cleared;
    level = totalLines / 10 + 1;

    if (score > highScore)
    {
        highScore = score;
        saveHighScore();
    }
}

int Game::dropIntervalMs() const
{
    int interval = 500 - (level - 1) * 40;

    if (interval < 80)
    {
        interval = 80;
    }

    return interval;
}

int Game::loadHighScore() const
{
    std::ifstream file("highscore.txt");

    int value = 0;

    if (file >> value && value >= 0)
    {
        return value;
    }

    return 0;
}

void Game::saveHighScore() const
{
    std::ofstream file("highscore.txt");

    if (file)
    {
        file << highScore;
    }
    else
    {
        cout << "Could not save high score.\n";
    }
}

Piece Game::ghostPiece() const
{
    Piece ghost = piece;

    while (tryMove(board, ghost, 0, 1))
    {
    }

    return ghost;
}

void Game::restart()
{
    board.reset();

    piece = randomPiece();
    piece.setPosition((Board::kWidth - piece.getSize()) / 2, 0);
    next = randomPiece();

    score = 0;
    totalLines = 0;
    level = 1;

    paused = false;
    gameOver = false;
    running = true;
}