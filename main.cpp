#include "sudoku.h"

#include <iostream>
#include <chrono>
#include <cctype>
#include <limits>

using namespace std;

// ─── Utility ─────────────────────────────────────────────────────────────────

void waitEnter()
{
    cout << "\n  Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ─── Visualization prompt ────────────────────────────────────────────────────

// Returns the chosen delay in ms (0 = no visualization).
int askVisualization()
{
    char choice;
    cout << "\n  Enable real-time visualization? (Y/N): ";
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    choice = toupper(choice);

    if (choice != 'Y')
    {
        cout << "  Visualization OFF — solving instantly.\n";
        return 0;
    }

    cout << "\n  Select speed:\n";
    cout << "    1. Slow   (300 ms per step)\n";
    cout << "    2. Medium (80 ms per step)\n";
    cout << "    3. Fast   (15 ms per step)\n";
    cout << "  Choice (1-3): ";

    int s = 2;
    cin >> s;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    switch (s)
    {
        case 1:  cout << "  Speed: Slow\n";   return 300;
        case 3:  cout << "  Speed: Fast\n";   return 15;
        default: cout << "  Speed: Medium\n"; return 80;
    }
}

// ─── Shared solve routine ────────────────────────────────────────────────────

// Displays initial board, asks for visualization, solves, shows result.
void runSolve(const char* label, int board[MAX_SIZE][MAX_SIZE])
{
    // Show initial state
    clearScreen();
    cout << "\n  ---------------------------------------\n";
    cout << "  " << label << " -- Initial State\n";
    cout << "  ---------------------------------------\n\n";
    displayBoard(board);

    // Validate
    if (!validateBoard(board))
    {
        cout << "\n  [ERROR] Puzzle has duplicate numbers — please fix and retry.\n";
        waitEnter();
        return;
    }

    // Ask visualization preference
    visualDelay   = askVisualization();
    visualEnabled = (visualDelay > 0);

    cout << "\n  Press Enter to start solving...";
    cin.get();

    // Solve and time it
    backtrackCount = 0;
    auto t0     = chrono::high_resolution_clock::now();
    bool solved = solveSudoku(board);
    auto t1     = chrono::high_resolution_clock::now();
    double ms   = chrono::duration<double, milli>(t1 - t0).count();

    // Show final state
    clearScreen();
    cout << "\n  ---------------------------------------\n";
    cout << "  " << label << " -- " << (solved ? "SOLVED" : "UNSOLVABLE") << "\n";
    cout << "  ---------------------------------------\n\n";
    displayBoard(board);
    printSummary(label, solved, backtrackCount, ms);

    waitEnter();
}

// ─── Preset puzzle launcher ──────────────────────────────────────────────────

void solvePuzzle(const char* label, void (*loader)(int[MAX_SIZE][MAX_SIZE]))
{
    int board[MAX_SIZE][MAX_SIZE] = {};
    loader(board);          // also sets gridSize / boxSize
    runSolve(label, board);
}

// ─── Custom puzzle launcher ──────────────────────────────────────────────────

void solveCustom(int size)
{
    gridSize = size;
    boxSize  = (size == 4) ? 2 : 3;

    int board[MAX_SIZE][MAX_SIZE] = {};

    clearScreen();
    cout << "\n  ---------------------------------------\n";
    cout << "  Custom " << size << "x" << size << " Puzzle Input\n";
    cout << "  ---------------------------------------\n";

    inputCustomPuzzle(board, size);

    // Show what was entered before solving
    clearScreen();
    cout << "\n  ---------------------------------------\n";
    cout << "  Custom " << size << "x" << size << " -- Your Puzzle\n";
    cout << "  ---------------------------------------\n\n";
    displayBoard(board);

    // Build label string
    char label[32];
    snprintf(label, sizeof(label), "Custom %dx%d", size, size);

    runSolve(label, board);
}

// ─── 9x9 sub-menu ────────────────────────────────────────────────────────────

void menu9x9()
{
    int choice;
    while (true)
    {
        clearScreen();
        cout << "\n  +----------------------------------------+\n";
        cout << "  |           9x9 SUDOKU SOLVER            |\n";
        cout << "  +----------------------------------------+\n";
        cout << "\n  1. Solve Easy Puzzle (preset)\n";
        cout << "  2. Solve Hard Puzzle (preset)\n";
        cout << "  3. Enter My Own 9x9 Puzzle\n";
        cout << "  4. Back\n";
        cout << "\n  Choice (1-4): ";

        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (cin.fail()) { cin.clear(); continue; }

        switch (choice)
        {
            case 1: solvePuzzle("Easy 9x9", loadEasyPuzzle);  break;
            case 2: solvePuzzle("Hard 9x9", loadHardPuzzle);  break;
            case 3: solveCustom(9);                            break;
            case 4: return;
        }
    }
}

// ─── 4x4 sub-menu ────────────────────────────────────────────────────────────

void menu4x4()
{
    int choice;
    while (true)
    {
        clearScreen();
        cout << "\n  +----------------------------------------+\n";
        cout << "  |           4x4 SUDOKU SOLVER            |\n";
        cout << "  +----------------------------------------+\n";
        cout << "\n  1. Solve Easy Puzzle (preset)\n";
        cout << "  2. Solve Hard Puzzle (preset)\n";
        cout << "  3. Enter My Own 4x4 Puzzle\n";
        cout << "  4. Back\n";
        cout << "\n  Choice (1-4): ";

        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (cin.fail()) { cin.clear(); continue; }

        switch (choice)
        {
            case 1: solvePuzzle("Easy 4x4", loadEasy4x4Puzzle); break;
            case 2: solvePuzzle("Hard 4x4", loadHard4x4Puzzle); break;
            case 3: solveCustom(4);                              break;
            case 4: return;
        }
    }
}

// ─── Main menu ───────────────────────────────────────────────────────────────

int main()
{
    int choice;
    while (true)
    {
        clearScreen();
        cout << "\n  +----------------------------------------+\n";
        cout << "  |       SUDOKU SOLVER (Backtracking)     |\n";
        cout << "  +----------------------------------------+\n";
        cout << "\n  1. 9x9 Sudoku\n";
        cout << "  2. 4x4 Sudoku\n";
        cout << "  3. Exit\n";
        cout << "\n  Choice (1-3): ";

        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (cin.fail()) { cin.clear(); continue; }

        switch (choice)
        {
            case 1: menu9x9(); break;
            case 2: menu4x4(); break;
            case 3:
                clearScreen();
                cout << "\n  Goodbye!\n\n";
                return 0;
        }
    }
}
