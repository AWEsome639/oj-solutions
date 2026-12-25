#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read the 8x8 grid
    vector<string> S(8);
    for (int i = 0; i < 8; ++i) {
        cin >> S[i];
    }

    // Arrays to mark if a row or column has a piece
    bool row_has_piece[8] = {false};
    bool col_has_piece[8] = {false};

    // Mark rows and columns that have at least one piece
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            if (S[i][j] == '#') {
                row_has_piece[i] = true;
                col_has_piece[j] = true;
            }
        }
    }

    // Count the number of safe empty squares
    int ans = 0;
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            // The square must be empty and its row and column must have no pieces
            if (S[i][j] == '.' && !row_has_piece[i] && !col_has_piece[j]) {
                ++ans;
            }
        }
    }

    cout << ans << endl;
    return 0;
}
