#include <iostream>
#include "evaluation.h"
#include "board.h"
using namespace std;

int getPSQTBonus(int piece, int row, int col) {
    int type = abs(piece);
    int r    = (piece > 0) ? row : (7 - row);

    if(type == PAWN)   return PAWN_TABLE[r][col];
    if(type == KNIGHT) return KNIGHT_TABLE[r][col];
    if(type == BISHOP) return BISHOP_TABLE[r][col];
    if(type == ROOK)   return ROOK_TABLE[r][col];
    if(type == QUEEN)  return QUEEN_TABLE[r][col];
    if(type == KING)   return KING_TABLE[r][col];
    return 0;
}

int getMaterialScore() {
    int score = 0;

    for(int row = 0; row < 8; row++) {
        for(int col = 0; col < 8; col++) {
            int piece = board[row][col];

            if(piece == EMPTY)     continue;
            if(abs(piece) == KING) continue;

            int value = PIECE_VALUE[abs(piece)];
            int psqt  = getPSQTBonus(piece, row, col);

            if(piece > 0) score += value + psqt;
            if(piece < 0) score -= value + psqt;
        }
    }

    return score;
}

int evaluate() {
    return getMaterialScore();
}

void printWhoIsWinning() {
    int score = evaluate();

    if(score > 150)
        cout << "White is winning! (+" << score << " cp)\n";
    else if(score < -150)
        cout << "Black is winning! (" << score << " cp)\n";
    else
        cout << "Position is equal (" << score << " cp)\n";
}