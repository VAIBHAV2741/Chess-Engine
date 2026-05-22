
#include <cmath>
#include "moves.h"

int knightOffsets[8] = {-17, -15, -10, -6, 6, 10, 15, 17};

int rookDirs[4] = {8, -8, 1, -1};

int bishopDirs[4] = {9, 7, -9, -7};

int kingOffsets[8] = {8, -8, 1, -1, 9, 7, -9, -7};

void makeMove(Move m) {

    board[m.to] = m.piece;
    board[m.from] = EMPTY;
}

void undoMove(Move m) {

    board[m.from] = m.piece;
    board[m.to] = m.captured;
}

void generateKnightMoves(int from, int side) {

    for(int i = 0; i < 8; i++) {

        int to = from + knightOffsets[i];

        if(to < 0 || to > 63) continue;

        if(abs(FILE(to) - FILE(from)) > 2) continue;

        if(board[to] * side > 0) continue;

        moveList[moveCount++] = {from, to, KNIGHT * side, board[to]};
    }
}

void generateSlidingMoves(int from, int piece, int* dirs, int nDirs, int side) {

    for(int d = 0; d < nDirs; d++) {

        int sq = from + dirs[d];

        while(sq >= 0 && sq <= 63) {

            if(abs(FILE(sq) - FILE(sq - dirs[d])) > 1) break;

            if(board[sq] * side > 0) break;

            moveList[moveCount++] = {from, sq, piece * side, board[sq]};

            if(board[sq] * side < 0) break;

            sq += dirs[d];
        }
    }
}

void generatePawnMoves(int from, int side) {

    int dir = 8 * side;

    int start = (side == 1) ? 1 : 6;

    int to = from + dir;

    if(to >= 0 && to <= 63 && board[to] == EMPTY)
        moveList[moveCount++] = {from, to, PAWN * side, 0};

    if(RANK(from) == start &&
       board[from + dir] == EMPTY &&
       board[from + 2 * dir] == EMPTY)
    {
        moveList[moveCount++] =
        {from, from + 2 * dir, PAWN * side, 0};
    }

    int capDirs[2] = {dir + 1, dir - 1};

    for(int c : capDirs) {

        int cap = from + c;

        if(cap < 0 || cap > 63) continue;

        if(abs(FILE(cap) - FILE(from)) != 1) continue;

        if(board[cap] * side < 0)
            moveList[moveCount++] =
            {from, cap, PAWN * side, board[cap]};
    }
}

void generateKingMoves(int from, int side) {

    for(int i = 0; i < 8; i++) {

        int to = from + kingOffsets[i];

        if(to < 0 || to > 63) continue;

        if(abs(FILE(to) - FILE(from)) > 1) continue;

        if(board[to] * side > 0) continue;

        moveList[moveCount++] =
        {from, to, KING * side, board[to]};
    }
}

bool isSquareAttacked(int sq, int side) {

    for(int i = 0; i < 8; i++) {

        int from = sq + knightOffsets[i];

        if(from < 0 || from > 63) continue;

        if(abs(FILE(from) - FILE(sq)) > 2) continue;

        if(board[from] == -KNIGHT * side)
            return true;
    }

    for(int d = 0; d < 4; d++) {

        int s = sq + rookDirs[d];

        while(s >= 0 && s <= 63 &&
              abs(FILE(s) - FILE(s - rookDirs[d])) <= 1)
        {
            if(board[s] != EMPTY) {

                if(board[s] == -ROOK * side) return true;

                if(board[s] == -QUEEN * side) return true;

                break;
            }

            s += rookDirs[d];
        }
    }

    for(int d = 0; d < 4; d++) {

        int s = sq + bishopDirs[d];

        while(s >= 0 && s <= 63 &&
              abs(FILE(s) - FILE(s - bishopDirs[d])) <= 1)
        {
            if(board[s] != EMPTY) {

                if(board[s] == -BISHOP * side) return true;

                if(board[s] == -QUEEN * side) return true;

                break;
            }

            s += bishopDirs[d];
        }
    }

    int pawnDirs[2] = {-side * 8 + 1, -side * 8 - 1};

    for(int c : pawnDirs) {

        int from = sq + c;

        if(from < 0 || from > 63) continue;

        if(abs(FILE(from) - FILE(sq)) != 1) continue;

        if(board[from] == -PAWN * side)
            return true;
    }

    for(int i = 0; i < 8; i++) {

        int from = sq + kingOffsets[i];

        if(from < 0 || from > 63) continue;

        if(abs(FILE(from) - FILE(sq)) > 1) continue;

        if(board[from] == -KING * side)
            return true;
    }

    return false;
}

bool isInCheck(int side) {

    int kingSq = -1;

    for(int i = 0; i < 64; i++) {

        if(board[i] == KING * side) {

            kingSq = i;
            break;
        }
    }

    return isSquareAttacked(kingSq, side);
}

void generateAllMoves(int side) {

    moveCount = 0;

    for(int sq = 0; sq < 64; sq++) {

        int piece = board[sq];

        if(piece * side <= 0) continue;

        int type = abs(piece);

        if(type == PAWN)
            generatePawnMoves(sq, side);

        if(type == KNIGHT)
            generateKnightMoves(sq, side);

        if(type == BISHOP)
            generateSlidingMoves(sq, BISHOP, bishopDirs, 4, side);

        if(type == ROOK)
            generateSlidingMoves(sq, ROOK, rookDirs, 4, side);

        if(type == QUEEN) {

            generateSlidingMoves(sq, QUEEN, bishopDirs, 4, side);

            generateSlidingMoves(sq, QUEEN, rookDirs, 4, side);
        }

        if(type == KING)
            generateKingMoves(sq, side);
    }
}

void getLegalMoves(int side) {

    generateAllMoves(side);

    legalCount = 0;

    for(int i = 0; i < moveCount; i++) {

        makeMove(moveList[i]);

        if(!isInCheck(side))
            legalMoves[legalCount++] = moveList[i];

        undoMove(moveList[i]);
    }
}

