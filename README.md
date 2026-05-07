# Sudoku Solver — Recursive Backtracking Visualization

A C++11 console application that solves 9×9 Sudoku puzzles using **recursive backtracking** and visualizes every step in real-time.

---

## Features

- Recursive backtracking algorithm with full constraint checking
- Real-time visualization: watch numbers appear and disappear as the algorithm works
- Configurable delay (or instant solve for benchmarking)
- Backtrack counter and execution timer
- Pre-loaded Easy and Hard puzzles
- Cross-platform: Linux, macOS, Windows

---

## Project Structure

```
sudoku_solver/
├── main.cpp       — Entry point: menu, timing, puzzle selection
├── sudoku.cpp     — Algorithm: isSafe, solveSudoku, display, puzzles
├── sudoku.h       — Header: declarations, constants, extern globals
├── Makefile       — Build script
├── README.md      — This file
└── ANALYSIS.md    — Algorithm complexity analysis and benchmarks
```

---

## Compilation

### Linux / macOS

```bash
# Using make
make

# Or manually
g++ -std=c++11 -Wall -Wextra -O2 -o sudoku_solver main.cpp sudoku.cpp
```

### Windows (MinGW / MSYS2)

```bash
# Using make
mingw32-make

# Or manually
g++ -std=c++11 -Wall -Wextra -O2 -o sudoku_solver.exe main.cpp sudoku.cpp
```

### Windows (Visual Studio Developer Command Prompt)

```cmd
cl /EHsc /std:c++17 main.cpp sudoku.cpp /Fe:sudoku_solver.exe
```

Requires: g++ 4.8+ (supports C++11) or any C++11-compatible compiler.

---

## Running the Program

```bash
./sudoku_solver          # Linux/macOS
sudoku_solver.exe        # Windows
```

### Main Menu

```
  ╔════════════════════════════════════════╗
  ║       SUDOKU SOLVER (Backtracking)     ║
  ╚════════════════════════════════════════╝

  1. Solve Easy Puzzle
  2. Solve Hard Puzzle
  3. Exit

  Enter choice (1-3):
```

### Visualization Prompt

```
  Enable real-time visualization? (Y/N):
```

- **Y** — Watch every placement and backtrack with a 100 ms delay
- **N** — Solve instantly (best for timing benchmarks)

### Sample Output During Solve

```
  Placing 4 at (2, 3)   Backtracks so far: 7

  + ------- + ------- + ------- +
  | 5 3 .   | . 7 .   | . . .   |
  | 6 . .   | 1 9 5   | . . .   |
  | . 9 8   | 4 . .   | . 6 .   |
  + ------- + ------- + ------- +
  | 8 . .   | . 6 .   | . . 3   |
  | 4 . .   | 8 . 3   | . . 1   |
  | 7 . .   | . 2 .   | . . 6   |
  + ------- + ------- + ------- +
  | . 6 .   | . . .   | 2 8 .   |
  | . . .   | 4 1 9   | . . 5   |
  | . . .   | . 8 .   | . 7 9   |
  + ------- + ------- + ------- +
```

### Summary Report

```
  ========================================
              SOLVE SUMMARY
  ========================================
  Puzzle    : Easy
  Status    : SOLVED ✓
  Backtracks: 23
  Time      : 45.12 ms
  ========================================
```

---

## Test Cases

| Puzzle | Given Cells | Expected Backtracks | Expected Time |
|--------|-------------|---------------------|---------------|
| Easy   | ~35         | 5 – 50              | < 100 ms      |
| Hard   | ~22         | 100 – 1000+         | 1 – 10 s      |

---

## Cleaning Up

```bash
make clean
```

---

## Requirements

- C++11 or higher
- Standard library only (no external dependencies)
- Terminal with ANSI escape support (Linux/macOS) or Windows console
