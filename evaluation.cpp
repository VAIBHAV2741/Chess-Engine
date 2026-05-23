// ═══════════════════════════════════════════════
// evaluation.cpp
// Board dekh ke score nikalna — kaun jeet raha hai
// Positive = White winning, Negative = Black winning
// ═══════════════════════════════════════════════

#include <iostream>
#include "evaluation.h"
#include "moves.h"
using namespace std;

// ═══════════════════════════════════════════════
// GET MATERIAL SCORE
// Poore board pe ghoom ke har piece ki price jodo
// White ki prices + karo, Black ki prices - karo
// ═══════════════════════════════════════════════

int getMaterialScore() {
    int score = 0;

    // har cell pe jao — 8 rows, 8 columns
    for(int row = 0; row < 8; row++) {
        for(int col = 0; col < 8; col++) {
            int piece = board[row * 8 + col];

            // empty cell — kuch nahi karna
            if(piece == EMPTY) continue;

            // King ka material score add nahi karna (game ends at checkmate)
            if(abs(piece) == KING) continue;

            // piece ki price nikalo — abs() se negative nahi aayega
            int value = PIECE_VALUE[abs(piece)];

            // white piece hai toh add karo, black hai toh minus karo
            if(piece > 0) score += value;
            if(piece < 0) score -= value;
        }
    }

    return score;
}

// ═══════════════════════════════════════════════
// EVALUATE
// Abhi sirf material score return karta hai
// Baad mein position bonus bhi add karenge
// ═══════════════════════════════════════════════

int evaluate() {

    // material score nikalo
    int score = getMaterialScore();
    return score;
}

// ═══════════════════════════════════════════════
// PRINT WHO IS WINNING
// Score dekh ke human readable message print karo
// ±150 ke andar = equal, bahar = koi winning
// ═══════════════════════════════════════════════

void printWhoIsWinning() {
    int score = evaluate();

    // score ke hisaab se message print karo
    if(score > 150)
        cout << "♔ White is winning! (+" << score << " cp)\n";
    else if(score < -150)
        cout << "♚ Black is winning! (" << score << " cp)\n";
    else
        cout << "═ Position is equal (" << score << " cp)\n";
}