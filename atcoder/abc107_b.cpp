#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int H, W;
    cin >> H >> W;
    vector<string> grid(H);
    for (int i = 0; i < H; ++i) {
        cin >> grid[i];
    }

    // Mark rows to keep: if the row has at least one '#'
    vector<bool> keep_row(H, false);
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (grid[i][j] == '#') {
                keep_row[i] = true;
                break;
            }
        }
    }

    // Mark columns to keep: if the column has at least one '#'
    vector<bool> keep_col(W, false);
    for (int j = 0; j < W; ++j) {
        for (int i = 0; i < H; ++i) {
            if (grid[i][j] == '#') {
                keep_col[j] = true;
                break;
            }
        }
    }

    // Output the compressed grid
    for (int i = 0; i < H; ++i) {
        if (!keep_row[i]) continue;
        for (int j = 0; j < W; ++j) {
            if (keep_col[j]) cout << grid[i][j];
        }
        cout << '\n';
    }
    return 0;
}
