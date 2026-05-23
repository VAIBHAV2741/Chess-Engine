#ifndef MOVELOGIC_H
#define MOVELOGIC_H

#include "board.h"

struct Move {
    int from;
    int to;
    int piece;
    int captured;
};

extern Move moveList[218];
extern int moveCount;

extern Move legalMoves[218];
extern int legalCount;

void makeMove(Move m);
void undoMove(Move m);

void generateKnightMoves(int from, int side);
void generateSlidingMoves(int from, int piece, int* dirs, int nDirs, int side);
void generatePawnMoves(int from, int side);
void generateKingMoves(int from, int side);

bool isSquareAttacked(int sq, int side);
bool isInCheck(int side);

void generateAllMoves(int side);
void getLegalMoves(int side);

#endif
