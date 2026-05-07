#include "sudoku.h"

#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>
#include <limits>
#include <string>

#ifdef _WIN32
  #include <windows.h>
#else
  #include <unistd.h>
#endif

// ─── Global state ────────────────────────────────────────────────────────────

int  backtrackCount = 0;
int  visualDelay    = 50;    // default 50 ms — fast but visible
bool visualEnabled  = false;
int  gridSize       = 9;
int  boxSize        = 3;

// ─── Screen management ───────────────────────────────────────────────────────

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    std::cout << "\033[2J\033[H";
    std::cout.flush();
#endif
}

// ─── Board display ───────────────────────────────────────────────────────────

void displayBoard(int board[MAX_SIZE][MAX_SIZE])
{
    // Build horizontal separator: e.g. "  + ------- + ------- + ------- +"
    std::string sep = "  +";
    for (int b = 0; b < gridSize / boxSize; b++)
    {
        for (int i = 0; i < boxSize * 2 + 1; i++) sep += "-";
        sep += "+";
    }

    std::cout << sep << "\n";

    for (int row = 0; row < gridSize; row++)
    {
        std::cout << "  | ";
        for (int col = 0; col < gridSize; col++)
        {
            if (board[row][col] == 0)
                std::cout << ".";
            else
                std::cout << board[row][col];

            if ((col + 1) % boxSize == 0 && col < gridSize - 1)
                std::cout << " | ";
            else if (col < gridSize - 1)
                std::cout << " ";
        }
        std::cout << " |\n";

        // Horizontal separator after every boxSize rows (except last)
        if ((row + 1) % boxSize == 0 && row < gridSize - 1)
            std::cout << sep << "\n";
    }

    std::cout << sep << "\n";
}

// ─── Constraint check ────────────────────────────────────────────────────────

bool isSafe(int board[MAX_SIZE][MAX_SIZE], int row, int col, int num)
{
    // Row
    for (int c = 0; c < gridSize; c++)
        if (board[row][c] == num) return false;

    // Column
    for (int r = 0; r < gridSize; r++)
        if (board[r][col] == num) return false;

    // Sub-box
    int br = (row / boxSize) * boxSize;
    int bc = (col / boxSize) * boxSize;
    for (int r = br; r < br + boxSize; r++)
        for (int c = bc; c < bc + boxSize; c++)
            if (board[r][c] == num) return false;

    return true;
}

// ─── Recursive backtracking solver ───────────────────────────────────────────

bool solveSudoku(int board[MAX_SIZE][MAX_SIZE])
{
    // Find next empty cell
    int emptyRow = -1, emptyCol = -1;
    bool found = false;

    for (int r = 0; r < gridSize && !found; r++)
        for (int c = 0; c < gridSize && !found; c++)
            if (board[r][c] == 0)
            {
                emptyRow = r;
                emptyCol = c;
                found = true;
            }

    // No empty cell → puzzle solved
    if (!found) return true;

    for (int num = 1; num <= gridSize; num++)
    {
        if (isSafe(board, emptyRow, emptyCol, num))
        {
            // ── PLACEMENT ────────────────────────────────────────────────
            board[emptyRow][emptyCol] = num;

            if (visualEnabled)
            {
                clearScreen();
                std::cout << "\n  Placing " << num
                          << " at (" << emptyRow + 1 << "," << emptyCol + 1 << ")"
                          << "   Backtracks: " << backtrackCount << "\n\n";
                displayBoard(board);
                std::this_thread::sleep_for(std::chrono::milliseconds(visualDelay));
            }

            if (solveSudoku(board)) return true;

            // ── BACKTRACK ────────────────────────────────────────────────
            board[emptyRow][emptyCol] = 0;
            backtrackCount++;

            if (visualEnabled)
            {
                clearScreen();
                std::cout << "\n  Backtrack at ("
                          << emptyRow + 1 << "," << emptyCol + 1 << ")"
                          << "   Backtracks: " << backtrackCount << "\n\n";
                displayBoard(board);
                std::this_thread::sleep_for(std::chrono::milliseconds(visualDelay));
            }
        }
    }

    return false;
}

// ─── Board utilities ─────────────────────────────────────────────────────────

void copyBoard(int src[MAX_SIZE][MAX_SIZE], int dst[MAX_SIZE][MAX_SIZE])
{
    for (int r = 0; r < MAX_SIZE; r++)
        for (int c = 0; c < MAX_SIZE; c++)
            dst[r][c] = src[r][c];
}

bool validateBoard(int board[MAX_SIZE][MAX_SIZE])
{
    for (int r = 0; r < gridSize; r++)
    {
        for (int c = 0; c < gridSize; c++)
        {
            int val = board[r][c];
            if (val == 0) continue;

            if (val < 1 || val > gridSize)
            {
                std::cerr << "\n  [ERROR] Value " << val
                          << " out of range at row " << r + 1
                          << ", col " << c + 1 << "\n";
                return false;
            }

            // Temporarily clear to check for duplicates
            board[r][c] = 0;
            bool safe = isSafe(board, r, c, val);
            board[r][c] = val;

            if (!safe)
            {
                std::cerr << "\n  [ERROR] Duplicate " << val
                          << " at row " << r + 1
                          << ", col " << c + 1 << "\n";
                return false;
            }
        }
    }
    return true;
}

// ─── Custom puzzle input ─────────────────────────────────────────────────────

void inputCustomPuzzle(int board[MAX_SIZE][MAX_SIZE], int size)
{
    // Zero the whole board first
    for (int r = 0; r < MAX_SIZE; r++)
        for (int c = 0; c < MAX_SIZE; c++)
            board[r][c] = 0;

    std::cout << "\n  Enter the puzzle row by row." << std::endl;
    std::cout << "  Use 0 for empty cells, separate numbers with spaces." << std::endl;
    std::cout << "  Valid digits: 1-" << size << "  (0 = empty)\n" << std::endl;

    for (int r = 0; r < size; r++)
    {
        bool rowOk = false;
        while (!rowOk)
        {
            std::cout << "  Row " << r + 1 << ": ";
            rowOk = true;

            for (int c = 0; c < size; c++)
            {
                int val;
                if (!(std::cin >> val))
                {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "  [!] Invalid input. Re-enter row " << r + 1 << ": ";
                    rowOk = false;
                    break;
                }
                if (val < 0 || val > size)
                {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "  [!] Numbers must be 0-" << size
                              << ". Re-enter row " << r + 1 << ": ";
                    rowOk = false;
                    break;
                }
                board[r][c] = val;
            }

            if (rowOk)
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

// ─── Pre-defined 9x9 puzzles ─────────────────────────────────────────────────

void loadEasyPuzzle(int board[MAX_SIZE][MAX_SIZE])
{
    gridSize = 9; boxSize = 3;

    int src[MAX_SIZE][MAX_SIZE] = {
        {5, 3, 0,  0, 7, 0,  0, 0, 0},
        {6, 0, 0,  1, 9, 5,  0, 0, 0},
        {0, 9, 8,  0, 0, 0,  0, 6, 0},
        {8, 0, 0,  0, 6, 0,  0, 0, 3},
        {4, 0, 0,  8, 0, 3,  0, 0, 1},
        {7, 0, 0,  0, 2, 0,  0, 0, 6},
        {0, 6, 0,  0, 0, 0,  2, 8, 0},
        {0, 0, 0,  4, 1, 9,  0, 0, 5},
        {0, 0, 0,  0, 8, 0,  0, 7, 9}
    };
    copyBoard(src, board);
}

void loadHardPuzzle(int board[MAX_SIZE][MAX_SIZE])
{
    gridSize = 9; boxSize = 3;

    int src[MAX_SIZE][MAX_SIZE] = {
        {0, 0, 0,  0, 0, 0,  0, 0, 0},
        {0, 0, 0,  0, 0, 3,  0, 8, 5},
        {0, 0, 1,  0, 2, 0,  0, 0, 0},
        {0, 0, 0,  5, 0, 7,  0, 0, 0},
        {0, 0, 4,  0, 0, 0,  1, 0, 0},
        {0, 9, 0,  0, 0, 0,  0, 0, 0},
        {5, 0, 0,  0, 0, 0,  0, 7, 3},
        {0, 0, 2,  0, 1, 0,  0, 0, 0},
        {0, 0, 0,  0, 4, 0,  0, 0, 9}
    };
    copyBoard(src, board);
}

// ─── Pre-defined 4x4 puzzles ─────────────────────────────────────────────────

void loadEasy4x4Puzzle(int board[MAX_SIZE][MAX_SIZE])
{
    gridSize = 4; boxSize = 2;

    // Zero everything first
    for (int r = 0; r < MAX_SIZE; r++)
        for (int c = 0; c < MAX_SIZE; c++)
            board[r][c] = 0;

    // Easy: 8 of 16 cells given
    int src[4][4] = {
        {1, 0,  3, 0},
        {0, 3,  0, 1},
        {3, 0,  1, 0},
        {0, 1,  0, 3}
    };
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            board[r][c] = src[r][c];
}

void loadHard4x4Puzzle(int board[MAX_SIZE][MAX_SIZE])
{
    gridSize = 4; boxSize = 2;

    // Zero everything first
    for (int r = 0; r < MAX_SIZE; r++)
        for (int c = 0; c < MAX_SIZE; c++)
            board[r][c] = 0;

    // Hard: only 4 cells given
    int src[4][4] = {
        {0, 4,  0, 0},
        {0, 0,  3, 0},
        {0, 2,  0, 0},
        {0, 0,  0, 1}
    };
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            board[r][c] = src[r][c];
}

// ─── Summary report ──────────────────────────────────────────────────────────

void printSummary(const char* label, bool solved,
                  int backtracks, double elapsed_ms)
{
    std::cout << "\n  ========================================\n";
    std::cout << "              SOLVE SUMMARY               \n";
    std::cout << "  ========================================\n";
    std::cout << "  Puzzle    : " << label << "\n";
    std::cout << "  Grid      : " << gridSize << "x" << gridSize << "\n";
    std::cout << "  Status    : " << (solved ? "SOLVED" : "UNSOLVABLE") << "\n";
    std::cout << "  Backtracks: " << backtracks << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  Time      : " << elapsed_ms << " ms\n";
    std::cout << "  ========================================\n\n";
}
