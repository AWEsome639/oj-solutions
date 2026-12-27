#include <bits/stdc++.h>
using namespace std;

// DESDEHAS - Desde Hasta
// Decrypts the message as per the described process

int main() {
    while (true) {
        int cols;
        cin >> cols;
        if (cols == 0) break;
        string s;
        cin >> s;
        int len = s.size();
        int rows = len / cols;
        vector<string> grid(rows, string(cols, ' '));
        // Fill the grid row by row, alternating direction
        for (int r = 0; r < rows; ++r) {
            int start = r * cols;
            if (r % 2 == 0) {
                // left to right
                for (int c = 0; c < cols; ++c) {
                    grid[r][c] = s[start + c];
                }
            } else {
                // right to left
                for (int c = 0; c < cols; ++c) {
                    grid[r][cols - 1 - c] = s[start + c];
                }
            }
        }
        // Read column by column
        for (int c = 0; c < cols; ++c) {
            for (int r = 0; r < rows; ++r) {
                cout << grid[r][c];
            }
        }
        cout << '\n';
    }
    return 0;
}
