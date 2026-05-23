#include <iostream>
#include <string>
#include "board.h"
#include "evaluation.h"
#include "search.h"
using namespace std;

string squareToNotation(int sq) {
    char file = 'a' + (sq % 8);
    char rank = '1' + (sq / 8);
    string s = "";
    s += file;
    s += rank;
    return s;
}

int main() {

    setupBoard();
    printBoard();

    cout << "\nStarting Position:\n";
    printWhoIsWinning();

    Move best = getBestMove(1, 3);
    cout << "Best Move: " << squareToNotation(best.from) << squareToNotation(best.to) << "\n";

    return 0;
}