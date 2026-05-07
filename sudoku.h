#ifndef SUDOKU_H
#define SUDOKU_H

// Maximum supported grid size
#define MAX_SIZE 9

// ─── Globals (defined in sudoku.cpp) ─────────────────────────────────────────

extern int  backtrackCount; // incremented on every backtrack
extern int  visualDelay;    // ms between steps (0 = no visualization)
extern bool visualEnabled;  // true when visualization is on
extern int  gridSize;       // active grid size: 4 or 9
extern int  boxSize;        // active box size:  2 or 3

// ─── Core algorithm ──────────────────────────────────────────────────────────

/**
 * isSafe - Check if 'num' can be placed at board[row][col].
 * Validates row, column, and sub-box constraints.
 * Works for both 4x4 (boxSize=2) and 9x9 (boxSize=3).
 */
bool isSafe(int board[MAX_SIZE][MAX_SIZE], int row, int col, int num);

/**
 * solveSudoku - Recursively solve using backtracking (modifies board in-place).
 * Returns true if solved, false if unsolvable.
 */
bool solveSudoku(int board[MAX_SIZE][MAX_SIZE]);

// ─── Display ─────────────────────────────────────────────────────────────────

/** Print the board with box borders. Adapts to 4x4 or 9x9. */
void displayBoard(int board[MAX_SIZE][MAX_SIZE]);

/** Clear the terminal screen (cross-platform). */
void clearScreen();

// ─── Validation & input ──────────────────────────────────────────────────────

/** Validate that no given digit violates Sudoku rules. */
bool validateBoard(int board[MAX_SIZE][MAX_SIZE]);

/**
 * inputCustomPuzzle - Prompt the user to type a puzzle row by row.
 * @param board  Output grid
 * @param size   4 or 9
 */
void inputCustomPuzzle(int board[MAX_SIZE][MAX_SIZE], int size);

// ─── Pre-defined puzzles ─────────────────────────────────────────────────────

/** Load a pre-defined easy 9x9 puzzle. Sets gridSize=9, boxSize=3. */
void loadEasyPuzzle(int board[MAX_SIZE][MAX_SIZE]);

/** Load a pre-defined hard 9x9 puzzle. Sets gridSize=9, boxSize=3. */
void loadHardPuzzle(int board[MAX_SIZE][MAX_SIZE]);

/** Load a pre-defined easy 4x4 puzzle. Sets gridSize=4, boxSize=2. */
void loadEasy4x4Puzzle(int board[MAX_SIZE][MAX_SIZE]);

/** Load a pre-defined hard 4x4 puzzle. Sets gridSize=4, boxSize=2. */
void loadHard4x4Puzzle(int board[MAX_SIZE][MAX_SIZE]);

// ─── Utilities ───────────────────────────────────────────────────────────────

/** Copy src into dst (uses current gridSize). */
void copyBoard(int src[MAX_SIZE][MAX_SIZE], int dst[MAX_SIZE][MAX_SIZE]);

/**
 * printSummary - Print post-solve statistics.
 * @param label      Puzzle name
 * @param solved     Whether it was solved
 * @param backtracks Total backtrack count
 * @param elapsed_ms Solve time in milliseconds
 */
void printSummary(const char* label, bool solved,
                  int backtracks, double elapsed_ms);

#endif // SUDOKU_H
