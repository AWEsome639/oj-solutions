#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int H, W;
    cin >> H >> W;
    vector<string> S(H);
    for (int i = 0; i < H; ++i) {
        cin >> S[i];
    }

    // Find the rectangle that contains all the '#'
    int min_row = H, max_row = -1, min_col = W, max_col = -1;
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (S[i][j] == '#') {
                min_row = min(min_row, i);
                max_row = max(max_row, i);
                min_col = min(min_col, j);
                max_col = max(max_col, j);
            }
        }
    }

    // The rectangle is from (min_row, min_col) to (max_row, max_col)
    // The missing cookie is the only '.' in this rectangle
    for (int i = min_row; i <= max_row; ++i) {
        for (int j = min_col; j <= max_col; ++j) {
            if (S[i][j] == '.') {
                // Output is 1-based
                cout << (i + 1) << " " << (j + 1) << endl;
                return 0;
            }
        }
    }

    // Should not reach here
    return 0;
}
