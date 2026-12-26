#include <bits/stdc++.h>
using namespace std;

// Check if a vector of 9 ints contains exactly 1..9 each once
bool is_valid(const vector<int>& v) {
    // Use a bool array to mark presence
    bool seen[10] = {};
    for (int x : v) {
        if (x < 1 || x > 9) return false;
        if (seen[x]) return false;
        seen[x] = true;
    }
    return true;
}

int main() {
    // Read the 9x9 grid
    int A[9][9];
    for (int i = 0; i < 9; ++i)
        for (int j = 0; j < 9; ++j)
            cin >> A[i][j];

    // Check rows
    for (int i = 0; i < 9; ++i) {
        vector<int> row(9);
        for (int j = 0; j < 9; ++j)
            row[j] = A[i][j];
        if (!is_valid(row)) {
            cout << "No\n";
            return 0;
        }
    }

    // Check columns
    for (int j = 0; j < 9; ++j) {
        vector<int> col(9);
        for (int i = 0; i < 9; ++i)
            col[i] = A[i][j];
        if (!is_valid(col)) {
            cout << "No\n";
            return 0;
        }
    }

    // Check 3x3 subgrids
    for (int bi = 0; bi < 3; ++bi) {
        for (int bj = 0; bj < 3; ++bj) {
            vector<int> block;
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)
                    block.push_back(A[bi*3 + i][bj*3 + j]);
            if (!is_valid(block)) {
                cout << "No\n";
                return 0;
            }
        }
    }

    cout << "Yes\n";
    return 0;
}
