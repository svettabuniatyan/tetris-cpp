#pragma once

#include "board.h"
#include "piece.h"
#include "input.h"

class Game {
public:
    Game();
    void run();

    bool handleInput(Key key);
    void tick();
    int dropIntervalMs() const;

    const Board& getBoard() const { return board; }
    const Piece& currentPiece() const { return piece; }
    const Piece& nextPiece() const { return next; }
    Piece ghostPiece() const;

    bool isPaused() const { return paused; }
    bool isGameOver() const { return gameOver; }
    int getScore() const { return score; }
    int getTotalLines() const { return totalLines; }
    int getLevel() const { return level; }
    int getHighScore() const { return highScore; }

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
    int highScore;

    void lockCurrent();
    void spawnNext();
    void addScore(int cleared);
    void draw() const;

    int loadHighScore() const;
    void saveHighScore() const;
    void restart();
};
