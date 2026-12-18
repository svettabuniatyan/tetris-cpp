#pragma once

#include "board.h"
#include "piece.h"
#include "input.h"

class Game
{
public:
    Game();
    void run();

private:
    Board board;
    Piece piece;
    Piece next;

    bool running;
    bool gameOver;

    int score;
    int totalLines;
    int level;

    bool paused;

    void tick();
    void lockCurrent();
    void spawnNext();
    void addScore(int cleared);
    int dropIntervalMs() const;

    void draw() const;
    bool handleInput(Key key);

    int loadHighScore() const;
    void saveHighScore() const;

    int highScore;

    Piece ghostPiece() const;

    void restart();
};