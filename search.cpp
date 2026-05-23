#include <iostream>
#include "search.h"
#include "board.h"
#include "moveLogic.h"
using namespace std;

int negamax(int depth, int alpha, int beta, int side) {

    if(depth == 0)
        return evaluate();

    getLegalMoves(side);
    int count = legalCount;

    if(count == 0) {
        if(isInCheck(side)) return -MATE_SCORE;
        return 0;
    }

    int best = -INF;

    for(int i = 0; i < count; i++) {
        makeMove(legalMoves[i]);
        int score = -negamax(depth - 1, -beta, -alpha, -side);
        undoMove(legalMoves[i]);

        if(score > best)  best  = score;
        if(score > alpha) alpha = score;
        if(alpha >= beta) break;
    }

    return best;
}

Move getBestMove(int side, int depth) {

    getLegalMoves(side);

    Move bestMove;
    int  bestScore = -INF;

    for(int i = 0; i < legalCount; i++) {
        makeMove(legalMoves[i]);
        int score = -negamax(depth - 1, -INF, INF, -side);
        undoMove(legalMoves[i]);

        if(score > bestScore) {
            bestScore = score;
            bestMove  = legalMoves[i];
        }
    }

    cout << "Best Score: " << bestScore << "\n";
    return bestMove;
}