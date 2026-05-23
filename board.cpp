
#include <iostream>
#include "moves.h"

using namespace std;

int board[64];

Move moveList[218];
int moveCount = 0;

Move legalMoves[218];
int legalCount = 0;

void setupBoard() {

    board[0]=ROOK;  board[1]=KNIGHT; board[2]=BISHOP; board[3]=QUEEN;
    board[4]=KING;  board[5]=BISHOP; board[6]=KNIGHT; board[7]=ROOK;

    for(int i = 8; i <= 15; i++)
        board[i] = PAWN;

    for(int i = 16; i <= 47; i++)
        board[i] = EMPTY;

    for(int i = 48; i <= 55; i++)
        board[i] = -PAWN;

    board[56]=-ROOK; board[57]=-KNIGHT; board[58]=-BISHOP; board[59]=-QUEEN;
    board[60]=-KING; board[61]=-BISHOP; board[62]=-KNIGHT; board[63]=-ROOK;
}

void printBoard() {
    cout << "  +-----------------+" << endl;
    for (int row = 7; row >= 0; row--) {
        cout << row + 1 << " | ";
        for (int col = 0; col < 8; col++) {
            int piece = board[row * 8 + col];
            char c = '.';
            if (piece == PAWN) c = 'P';
            else if (piece == KNIGHT) c = 'N';
            else if (piece == BISHOP) c = 'B';
            else if (piece == ROOK) c = 'R';
            else if (piece == QUEEN) c = 'Q';
            else if (piece == KING) c = 'K';
            else if (piece == -PAWN) c = 'p';
            else if (piece == -KNIGHT) c = 'n';
            else if (piece == -BISHOP) c = 'b';
            else if (piece == -ROOK) c = 'r';
            else if (piece == -QUEEN) c = 'q';
            else if (piece == -KING) c = 'k';
            cout << c << " ";
        }
        cout << "|" << endl;
    }
    cout << "  +-----------------+" << endl;
    cout << "    a b c d e f g h" << endl;
}

