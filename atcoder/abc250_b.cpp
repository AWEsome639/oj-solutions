#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, A, B;
    cin >> N >> A >> B;

    // Total rows and columns in the final grid
    int total_rows = N * A;
    int total_cols = N * B;

    // For each row in the final grid
    for (int i = 0; i < total_rows; ++i) {
        string line;
        // For each column in the final grid
        for (int j = 0; j < total_cols; ++j) {
            // Determine which tile this cell belongs to
            int tile_row = i / A;
            int tile_col = j / B;
            // If the sum of tile_row and tile_col is even, it's a white tile
            if ((tile_row + tile_col) % 2 == 0) {
                line += '.';
            } else {
                line += '#';
            }
        }
        cout << line << '\n';
    }
    return 0;
}
