#ifndef MOVES_H
#define MOVES_H

using namespace std;

const int EMPTY  = 0;
const int PAWN   = 1;
const int KNIGHT = 2;
const int BISHOP = 3;
const int ROOK   = 4;
const int QUEEN  = 5;
const int KING   = 6;

#define RANK(sq) ((sq) / 8)
#define FILE(sq) ((sq) % 8)

struct Move {
    int from;
    int to;
    int piece;
    int captured;
};

extern int board[64];

extern Move moveList[218];
extern int moveCount;

extern Move legalMoves[218];
extern int legalCount;

void setupBoard();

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
