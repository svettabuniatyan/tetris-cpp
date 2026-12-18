#pragma once

#include "board.h"
#include "piece.h"

Piece randomPiece();

bool isValid(const Board &board, const Piece &piece);

void lockPiece(Board &board, const Piece &piece);

bool tryMove(const Board &board, Piece &piece, int dx, int dy);

bool tryRotate(const Board &board, Piece &piece);