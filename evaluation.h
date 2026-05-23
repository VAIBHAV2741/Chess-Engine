// ═══════════════════════════════════════════════
// evaluation.h
// Evaluation function ke declarations
// Yeh header file batati hai kya available hai
// ═══════════════════════════════════════════════

#ifndef EVALUATION_H
#define EVALUATION_H

// ═══════════════════════════════════════════════
// PIECE VALUES — centipawns mein
// Yeh prices engine use karta hai score nikalne ke liye
// ═══════════════════════════════════════════════

const int PIECE_VALUE[7] = {
    0,      // EMPTY = 0
    100,    // PAWN
    320,    // KNIGHT
    330,    // BISHOP
    500,    // ROOK
    900,    // QUEEN
    20000   // KING
};

// ═══════════════════════════════════════════════
// FUNCTION DECLARATIONS
// Yeh functions evaluation.cpp mein likhe hain
// ═══════════════════════════════════════════════

int  evaluate();               // board ka score nikalo
int  getMaterialScore();       // sirf pieces ki prices jodo
void printWhoIsWinning();      // "White is winning" print karo

#endif