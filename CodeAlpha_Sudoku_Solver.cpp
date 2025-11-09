#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

static const int N = 9;

// Print the Sudoku grid
void printGrid(const vector<vector<int>>& grid) {
    cout << "\n===== SUDOKU SOLUTION =====\n";
    for (int r = 0; r < N; ++r) {
        if (r % 3 == 0) cout << "+-------+-------+-------+\n";
        for (int c = 0; c < N; ++c) {
            if (c % 3 == 0) cout << "| ";
            cout << grid[r][c] << ' ';
        }
        cout << "|\n";
    }
    cout << "+-------+-------+-------+\n";
}

// Check if placing val at (row, col) is valid
bool isValid(const vector<vector<int>>& grid, int row, int col, int val) {
    // Row & Column
    for (int i = 0; i < N; ++i) {
        if (grid[row][i] == val) return false;
        if (grid[i][col] == val) return false;
    }
    // 3x3 subgrid
    int boxRow = (row / 3) * 3;
    int boxCol = (col / 3) * 3;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (grid[boxRow + r][boxCol + c] == val) return false;

    return true;
}

// Find next empty cell; returns true if found and sets row, col
bool findEmpty(const vector<vector<int>>& grid, int& row, int& col) {
    for (row = 0; row < N; ++row)
        for (col = 0; col < N; ++col)
            if (grid[row][col] == 0)
                return true;
    return false;
}

// Backtracking solver: fills grid in place; returns true if solved
bool solveSudoku(vector<vector<int>>& grid) {
    int row, col;
    if (!findEmpty(grid, row, col)) {
        // No empty cells → solved
        return true;
    }
    // Try digits 1..9
    for (int val = 1; val <= 9; ++val) {
        if (isValid(grid, row, col, val)) {
            grid[row][col] = val;
            if (solveSudoku(grid)) return true;
            grid[row][col] = 0; // backtrack
        }
    }
    return false; // trigger backtrack
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "=============================\n";
    cout << "        SUDOKU SOLVER        \n";
    cout << "=============================\n";
    cout << "Input a 9x9 grid with spaces; use 0 for empty cells.\n";
    cout << "Example (first row): 5 3 0 0 7 0 0 0 0\n\n";

    vector<vector<int>> grid(N, vector<int>(N, 0));
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            if (!(cin >> grid[r][c])) {
                cout << "Invalid input.\n";
                return 0;
            }
            if (grid[r][c] < 0 || grid[r][c] > 9) {
                cout << "Values must be between 0 and 9.\n";
                return 0;
            }
        }
    }

    if (solveSudoku(grid)) {
        printGrid(grid);
    } else {
        cout << "\nNo solution exists for the provided puzzle.\n";
    }
    return 0;
}


