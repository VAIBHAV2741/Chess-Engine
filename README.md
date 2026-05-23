# AntGravity Chess Engine

## What is this?
AntGravity is a lightweight, high-performance chess engine built completely from scratch in C++. It is designed with modularity, architectural clarity, and educational value in mind, targeting a playing strength of ~1000 ELO. It features a fast 1D array board representation, pseudo-legal move generation with check filtering, a custom evaluation function, and a Negamax search algorithm with Alpha-Beta pruning.

## Project Structure
Here is the layout of the project's source and header files, each serving a specific component of the engine:

- **`board.cpp`**: Implements the board representation, starting board setup (`setupBoard()`), and the beautiful `printBoard()` console renderer.
- **`board.h`**: Declares board-related constants (piece values), helper macros (`RANK`, `FILE`), and board functions.
- **`moveLogic.cpp`**: Core move generation and validation, including sliding rays, offsets, and check detection.
- **`moveLogic.h`**: Declares the `Move` structure and functions for making, undoing, and generating moves.
- **`moves.h`**: A compatibility header wrapper linking directly to `moveLogic.h`.
- **`evaluation.cpp`**: Implements material scoring evaluation and prints game state predictions.
- **`evaluation.h`**: Declares piece values in centipawns and evaluation function signatures.
- **`search.cpp`**: Core Negamax depth-based search and Alpha-Beta pruning algorithms.
- **`search.h`**: Declares search constants (`INF`, `MATE_SCORE`) and main search entry points.
- **`main.cpp`**: Main driver program that sets up the game, runs the evaluation, initiates the best-move search, and displays results.

## How to Compile & Run
Compile the chess engine using any C++17 compliant compiler (such as GCC/g++):

```bash
g++ -o chess_engine main.cpp board.cpp evaluation.cpp search.cpp -std=c++17
```

Run the compiled executable:
```bash
./chess_engine
```

---

## Day 1 — Board Representation & Move Generation
Our first milestone laid down the mathematical and structural foundation of the chessboard and chess moves.

### 1D Board Representation (8x8 Layout)
The chessboard is represented using a single **flat 64-element 1D array** (`board[64]`). Coordinates range from `0` (a1) to `63` (h8).
* **Piece Encoding:** 
  * Positive numbers represent **White** pieces.
  * Negative numbers represent **Black** pieces.
  * `0` represents an empty square.
* **Piece Values:**
  * `PAWN = 1`, `KNIGHT = 2`, `BISHOP = 3`, `ROOK = 4`, `QUEEN = 5`, `KING = 6`

### Move Representation
Moves are stored inside a highly-optimized `Move` struct to ensure high throughput during deep searches:
```cpp
struct Move {
    int from;      // Starting square (0-63)
    int to;        // Destination square (0-63)
    int piece;     // Moving piece code (signed)
    int captured;  // Captured piece code (0 if none)
};
```
* All generated moves are stored inside a dedicated flat array `moveList[218]` (since 218 is the maximum possible legal moves in any chess position).

### Move Generation Algorithms
1. **Knight Moves:** Generated using a fast pre-calculated offset table (`{-17, -15, -10, -6, 6, 10, 15, 17}`) combined with strict boundary checking to verify square distance (`abs(FILE(to) - FILE(from)) <= 2`) to handle wrapping.
2. **Sliding Pieces (Bishop, Rook, Queen):** Raycast along directional vectors until they hit a board boundary, a friendly piece (blocked), or an enemy piece (capture opportunity).
3. **Pawns:** Special cases handling pawn-specific rules:
   * Single push (`+8` or `-8` depending on color).
   * Double push (only from starting rank, verifying intermediate square is empty).
   * Diagonal captures (`+7, +9` or `-7, -9` depending on color) verifying an enemy piece is present.
4. **Legal Move Validation:** The engine employs a **Make/Undo** paradigm:
   * Generates all pseudo-legal moves.
   * Plays the move on the board (`makeMove`).
   * Evaluates if the friendly king is placed in check (`isInCheck`).
   * Reverts the move (`undoMove`).
   * Only adds safe, legal moves to `legalMoves[218]`.

---

## Day 2 — Evaluation & Search
Our second milestone introduced intelligence to the engine, allowing it to evaluate positions and search ahead.

### Centipawn-based Material Evaluation
The engine assesses how favorable a position is by summing up piece values using standard centipawn metrics:
* **Pawn:** 100 cp
* **Knight:** 320 cp
* **Bishop:** 330 cp
* **Rook:** 500 cp
* **Queen:** 900 cp
* *Note:* The **King** is skipped when adding piece values in `getMaterialScore()` because the King is never captured (the game ends on checkmate).

$$\text{Score} = \sum (\text{White Material}) - \sum (\text{Black Material})$$

A positive score indicates White is winning, whereas a negative score indicates Black is winning.

### Beyond Material: Search and Checkmate
While material is a vital baseline, relying on material alone fails in tactical situations (e.g. checkmate sequences). An engine must search future moves to evaluate if a move leads to a checkmate or a winning position.

### Negamax Search with Alpha-Beta Pruning
The search engine utilizes the recursive **Negamax** algorithm, which simplifies minimax by exploiting the zero-sum nature of chess:
$$\text{Negamax}(node) = \max(-\text{Negamax}(child))$$

* **Depth-based search:** By default, it searches at depth 3, checking thousands of board states in milliseconds.
* **Alpha-Beta Pruning:** It prunes branches of the search tree that are mathematically proven to be worse than previously evaluated moves (using boundaries `alpha` and `beta`), drastically reducing the search time.
* **Human-Readable UCI Move Notation:** Converts internal array coordinates (e.g., `21` and `35`) into standard chess coordinate notation (e.g., `f3d5`) using:
  ```cpp
  col = square % 8  // 'a' + col
  row = square / 8  // '1' + row
  ```
