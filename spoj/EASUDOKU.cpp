#include <bits/stdc++.h>
using namespace std;

// Sudoku solver for 9x9 grid
// Uses bitmask for row/col/box constraints
// Simple backtracking with MRV (minimum remaining values) heuristic

// Returns box index for cell (r, c)
inline int box_idx(int r, int c) {
    return (r / 3) * 3 + (c / 3);
}

// Finds the next empty cell with minimum candidates (MRV)
// Returns true if found, sets r, c; false if no empty cell
bool find_mrv(const vector<vector<int>>& grid, const int row[9], const int col[9], const int box[9], int& r, int& c) {
    int min_cnt = 10;
    r = -1; c = -1;
    for (int i = 0; i < 9; ++i) {
        for (int j = 0; j < 9; ++j) {
            if (grid[i][j] == 0) {
                int used = row[i] | col[j] | box[box_idx(i, j)];
                int cnt = 0;
                for (int d = 1; d <= 9; ++d) {
                    if (!(used & (1 << d))) ++cnt;
                }
                if (cnt < min_cnt) {
                    min_cnt = cnt;
                    r = i; c = j;
                    if (cnt == 1) return true; // can't get better than 1
                }
            }
        }
    }
    return r != -1;
}

// Backtracking solver
bool solve(vector<vector<int>>& grid, int row[9], int col[9], int box[9]) {
    int r, c;
    if (!find_mrv(grid, row, col, box, r, c)) {
        // No empty cell: solved
        return true;
    }
    int used = row[r] | col[c] | box[box_idx(r, c)];
    for (int d = 1; d <= 9; ++d) {
        if (!(used & (1 << d))) {
            // Place digit d
            grid[r][c] = d;
            row[r] |= (1 << d);
            col[c] |= (1 << d);
            box[box_idx(r, c)] |= (1 << d);
            if (solve(grid, row, col, box)) return true;
            // Backtrack
            grid[r][c] = 0;
            row[r] ^= (1 << d);
            col[c] ^= (1 << d);
            box[box_idx(r, c)] ^= (1 << d);
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        vector<vector<int>> grid(9, vector<int>(9));
        int row[9] = {}, col[9] = {}, box[9] = {};
        bool bad = false;
        for (int i = 0; i < 9; ++i) {
            for (int j = 0; j < 9; ++j) {
                int x;
                cin >> x;
                grid[i][j] = x;
                if (x) {
                    int b = box_idx(i, j);
                    if ((row[i] & (1 << x)) || (col[j] & (1 << x)) || (box[b] & (1 << x))) bad = true;
                    row[i] |= (1 << x);
                    col[j] |= (1 << x);
                    box[b] |= (1 << x);
                }
            }
        }
        if (!bad && solve(grid, row, col, box)) {
            for (int i = 0; i < 9; ++i) {
                for (int j = 0; j < 9; ++j) {
                    cout << grid[i][j];
                    if (j < 8) cout << ' ';
                }
                cout << '\n';
            }
        } else {
            cout << "No solution\n";
        }
    }
    return 0;
}
