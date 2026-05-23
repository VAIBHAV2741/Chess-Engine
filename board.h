#ifndef BOARD_H
#define BOARD_H

const int EMPTY  = 0;
const int PAWN   = 1;
const int KNIGHT = 2;
const int BISHOP = 3;
const int ROOK   = 4;
const int QUEEN  = 5;
const int KING   = 6;

#define RANK(sq) ((sq) / 8)
#define FILE(sq) ((sq) % 8)

extern int board[64];

void setupBoard();
void printBoard();

#endif
