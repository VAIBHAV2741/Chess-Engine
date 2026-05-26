#  Chess Engine in C++

A chess engine built from scratch in C++, targeting ~1000 ELO strength. Built as a learning project to understand how chess engines actually work under the hood — board representation, move generation, evaluation, and search algorithms.

---

## Project Structure

```
ChessEngine/
├── board.h          → piece constants, board declaration
├── board.cpp        → 8x8 board setup, printBoard()
├── moves.h          → Move struct, moveList declarations
├── moveLogic.cpp    → move generation, legal move validation
├── evaluation.h     → piece values, PSQT tables
├── evaluation.cpp   → material + positional scoring
├── search.h         → negamax, getBestMove declarations
├── search.cpp       → negamax search with alpha-beta pruning
└── main.cpp         → entry point
```

---

## How to Compile and Run

```bash
g++ -o chess_engine main.cpp board.cpp moveLogic.cpp evaluation.cpp search.cpp -std=c++17
./chess_engine
```

---

## How It Works

### 1. Board Representation

The entire chessboard is stored as an 8x8 integer matrix. Each cell holds one integer representing the piece on that square.

```
Positive = White piece
Negative = Black piece
Zero     = Empty square

PAWN=1  KNIGHT=2  BISHOP=3  ROOK=4  QUEEN=5  KING=6
```

Starting position in memory:

```
board[7] = {-4, -2, -3, -5, -6, -3, -2, -4}  ← Black back rank
board[6] = {-1, -1, -1, -1, -1, -1, -1, -1}  ← Black pawns
board[5] = { 0,  0,  0,  0,  0,  0,  0,  0}  ← empty
board[4] = { 0,  0,  0,  0,  0,  0,  0,  0}  ← empty
board[3] = { 0,  0,  0,  0,  0,  0,  0,  0}  ← empty
board[2] = { 0,  0,  0,  0,  0,  0,  0,  0}  ← empty
board[1] = { 1,  1,  1,  1,  1,  1,  1,  1}  ← White pawns
board[0] = { 4,  2,  3,  5,  6,  3,  2,  4}  ← White back rank
```

---

### 2. Move Representation

Every move is stored as a struct:

```cpp
struct Move {
    int from_row, from_col;  // where piece came from
    int to_row,   to_col;    // where piece is going
    int piece;               // which piece moved
    int captured;            // what was captured (0 = nothing)
};
```

All possible moves are stored in a flat array:

```cpp
Move moveList[218];   // 218 = max legal moves in any position
int  moveCount = 0;
```

---

### 3. Move Generation

Each piece type has its own generation logic:

**Knight** uses a fixed offset table — 8 possible L-shaped jumps from any square:

```cpp
int knightOffsets[8] = {-17, -15, -10, -6, 6, 10, 15, 17};
```

**Bishop, Rook, Queen** use Ray Casting — fire a ray in a direction and keep sliding until hitting a piece or the board edge:

```
Empty square   → add move, keep sliding
Enemy piece    → add capture, stop
Own piece      → stop
```

**Pawns** have special cases — forward push, double push from starting rank, diagonal captures only when enemy is present.

**King** checks all 8 surrounding squares.

---

### 4. Legal Move Validation

Not every generated move is legal. A move is illegal if it leaves your own king in check. Every candidate move goes through:

```
makeMove()     → apply move to board
isInCheck()    → is king now under attack?
undoMove()     → restore board

YES → illegal, discard
NO  → legal, keep
```

`isInCheck()` works by finding the king's square and checking if any enemy piece can attack it — using the same ray casting and offset logic from move generation.

---

### 5. Evaluation Function

The evaluation function scans the entire board and returns a score:

```
Score = White material + White PSQT bonus
      - Black material - Black PSQT bonus

Positive → White is winning
Negative → Black is winning
Zero     → Equal position
```

**Material values in centipawns (100cp = 1 pawn):**

```
Pawn   = 100
Knight = 320
Bishop = 330
Rook   = 500
Queen  = 900
```

**Piece Square Tables (PSQT)** add positional bonuses on top of material. Every piece has an 8x8 table of bonuses and penalties:

```
Knight PSQT (from White's perspective):

-50 -40 -30 -30 -30 -30 -40 -50
-40 -20   0   0   0   0 -20 -40
-30   0  10  15  15  10   0 -30
-30   5  15  20  20  15   5 -30   ← center bonus
-30   0  15  20  20  15   0 -30
-30   5  10  15  15  10   5 -30
-40 -20   0   5   5   0 -20 -40
-50 -40 -30 -30 -30 -30 -40 -50   ← corner penalty
```

Knight on d4: 320 + 20 = 340
Knight on a1: 320 - 50 = 270

For Black pieces the table is mirrored vertically (row index flipped) since Black advances in the opposite direction.

---

### 6. Search — Negamax with Alpha-Beta Pruning

The engine uses **Negamax** — a recursive algorithm that looks N moves into the future:

```
negamax(depth):
    if depth == 0:
        return evaluate()        ← score the position
    
    for every legal move:
        makeMove()
        score = -negamax(depth-1)  ← flip perspective!
        undoMove()
    
    return best score
```

The negative sign flips perspective at every level. What is good for me is bad for my opponent. One function handles both sides.

Checkmate is handled as:
```
No legal moves + in check  → return -99999 (losing)
No legal moves + not check → return 0 (stalemate)
```

**Alpha-Beta Pruning** cuts branches that will never be chosen:

```
Alpha = my best score so far (guaranteed floor)
Beta  = opponent's best score (their ceiling on me)

When Alpha >= Beta → PRUNE
Stop exploring this branch — opponent already has better elsewhere
```

Result:
```
Without pruning → 27,000 nodes at depth 3
With pruning    →  1,700 nodes at depth 3
Same result. 16x faster.
```

**Search depth = 3**, targeting ~1000 ELO strength.

---

### 7. Full Engine Flow

```
setupBoard()
      ↓
getLegalMoves(side)
      ↓
getBestMove(side, depth=3)
      ↓
negamax(depth=3, alpha, beta)
      ↓
negamax(depth=2) → negamax(depth=1) → negamax(depth=0)
      ↓
evaluate() → material score + PSQT bonus
      ↓
scores bubble back up the tree
      ↓
Best Move Selected → printed to terminal
```

---

## Current Limitations

```
→ No castling
→ No en passant
→ Pawn promotion defaults to queen only
→ No opening book
→ No transposition table (same position recalculated multiple times)
→ No iterative deepening
→ Static arrays instead of vectors (not modern C++)
→ No UCI protocol (cannot connect to chess GUIs yet)
```

---

## Roadmap

```
✅ Day 1 → Board representation + Move generation
✅ Day 2 → Evaluation function + Negamax search
✅ Day 3 → Alpha-Beta pruning
✅ Day 4 → Piece Square Tables (PSQT)
⬜ Day 5 → Castling + En passant
⬜ Day 6 → UCI Protocol — connect to Arena/Cute Chess GUI
⬜ Day 7 → Transposition Table
⬜ Day 8 → Vectors + modern C++ refactor
```

---

## ELO Estimate

```
Current (PSQT + Alpha-Beta depth 3) → ~1000 ELO
After transposition table           → ~1200 ELO
After deeper search (depth 5)       → ~1400 ELO
```

---

## References

- Shannon, C. (1950). Programming a Computer for Playing Chess
- Piece values and PSQT tables: chessprogramming.org
- Negamax algorithm: chessprogramming.org/Negamax
