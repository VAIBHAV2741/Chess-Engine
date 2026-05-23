#ifndef SEARCH_H
#define SEARCH_H

#include "moves.h"
#include "evaluation.h"

const int INF       =  999999;
const int MATE_SCORE = 99999;

int  negamax(int depth, int alpha, int beta, int side);
Move getBestMove(int side, int depth);

#endif