# Chess Engine in C++

A custom-built, lightweight C++ chess engine designed for performance, modularity, and educational clarity. This engine implements a robust flat 1D array board representation, pseudo-legal move generation, and check detection, laying a powerful foundation for building a full 1000+ ELO chess-playing agent.

---

## 🚀 Engine Architecture & Features

This project represents the core mechanics of a chess engine built from scratch using clean, modern C++17. Below is a comprehensive breakdown of the engine components and algorithms:

### 1. Board Representation
The board is represented using a single **flat 64-element 1D array** (`board[64]`).
* **Piece Encoding:** 
  * Positive numbers represent **White** pieces.
  * Negative numbers represent **Black** pieces.
  * `0` represents an empty square.
  
  ```cpp
  const int EMPTY  = 0;
  const int PAWN   = 1;
  const int KNIGHT = 2;
  const int BISHOP = 3;
  const int ROOK   = 4;
  const int QUEEN  = 5;
  const int KING   = 6;
  ```

* **Coordinate System & Helpers:**
  * Coordinates range from `0` (a1) to `63` (h8).
  * Helper macros for extracting rank and file:
    ```cpp
    #define RANK(sq) ((sq) / 8)
    #define FILE(sq) ((sq) % 8)
    ```

---

### 2. Move Representation
Moves are represented as a lightweight struct to maximize search performance:
```cpp
struct Move {
    int from;      // Starting square (0-63)
    int to;        // Destination square (0-63)
    int piece;     // Moving piece code (signed)
    int captured;  // Captured piece code (0 if none)
};
```

---

### 3. Move Generation & Validation
The engine utilizes a two-step move generation architecture:
1. **Pseudo-legal Move Generation (`generateAllMoves`):**
   * **Knight / King:** Uses fast offset arrays with boundary checking to verify square distance (`abs(FILE(to) - FILE(from))`).
   * **Pawns:** Generates single push, initial double push (verifying intermediate squares are empty), diagonal captures, and validates edge boundaries.
   * **Sliding Pieces (Rook, Bishop, Queen):** Raycasts in directional offsets until encountering a board boundary, blocking piece, or enemy capture opportunity.
2. **Legality Filtering (`getLegalMoves`):**
   * Generates all pseudo-legal moves.
   * Loops through them, applies the move on the board (`makeMove`), checks if the friendly king is left or placed in check (`isInCheck`), and reverts the move (`undoMove`).
   * Only safe moves are added to the final `legalMoves` list.

---

## 🛠️ How to Compile & Run

### Prerequisites
Make sure you have a modern C++ compiler (supporting C++17 or later) such as GCC, Clang, or MSVC.

### Compilation
Compile the project files using a terminal of your choice:

```bash
g++ -O2 -std=c++17 board.cpp moveLogic.cpp -o chess_engine
```

### Execution
Run the compiled executable:

On Windows:
```cmd
.\chess_engine.exe
```

On macOS / Linux:
```bash
./chess_engine
```

**Example Console Output (Standard Starting Position):**
```text
Legal moves: 20
from=1 to=16 piece=2
from=1 to=18 piece=2
...
[All 20 starting legal moves listed successfully]
```

---

## 🎯 Technical Roadmap to ~1000 ELO

To take this move-generator and turn it into a competitive playing engine, the following components are scheduled for implementation:

### A. Material Evaluation (Shannon's Classic Formula)
State evaluation using standard piece weightings:
$$\text{Score} = \sum (\text{White Material} + \text{White PSQT}) - \sum (\text{Black Material} + \text{Black PSQT})$$

* **Pawn:** 100 cp
* **Knight:** 320 cp
* **Bishop:** 330 cp
* **Rook:** 500 cp
* **Queen:** 900 cp
* **King:** 20000 cp

### B. Piece-Square Tables (PSQT)
Position bonuses depending on the squares pieces occupy (e.g., knights in the center, pawns advancing, king safely castled). Black's table is mirrored relative to White's (`sq ^ 56`).

### C. Negamax Search with Alpha-Beta Pruning
Searching the move tree using a Negamax formulation with Alpha-Beta pruning to reduce the branching factor.
```text
                  [Root Node (Max)]
                     /        \
             [Move A]          [Move B]
             /      \          /      \
          (Min)    (Min)    (Min)    (Min)
          /   \    /   \    /   \    /   \
         o     o  o     o  o     o  o     o  <-- Leaves (Quiescence Search)
```

### D. Quiescence Search
Prevents the **horizon effect** by continuing the search beyond the depth limit for active/tactical captures, stabilizing evaluation before returning scores.

### E. Move Ordering (MVV-LVA)
Orders moves before sorting to maximize Alpha-Beta pruning efficiency:
1. **MVV-LVA:** Most Valuable Victim - Least Valuable Attacker (e.g., $P \times Q$ before $Q \times P$).
2. **Quiet moves.**

### F. UCI (Universal Chess Interface) Protocol
Support standard commands like `uci`, `isready`, `ucinewgame`, `position`, `go depth 3`, and `quit` to run inside graphical interfaces like **Arena**, **Cute Chess**, or **Lichess**.

---

## 📄 License
This project is open-source and available under the [MIT License](LICENSE).
