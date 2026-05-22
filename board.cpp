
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

int main() {

    setupBoard();

    getLegalMoves(1);

    cout << "Legal moves: " << legalCount << endl;

    for(int i = 0; i < legalCount; i++) {

        cout << "from=" << legalMoves[i].from
             << " to="  << legalMoves[i].to
             << " piece=" << legalMoves[i].piece
             << endl;
    }

    return 0;
}

