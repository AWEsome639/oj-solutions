#include <bits/stdc++.h>
using namespace std;

// Maximum grid size
const int MAXN = 16;

// Directions: self, up, down, left, right
const int dr[5] = {0, -1, 1, 0, 0};
const int dc[5] = {0, 0, 0, -1, 1};

// Returns the bit at position c in row r of mask
inline bool getbit(uint16_t mask[], int r, int c) {
    return (mask[r] >> c) & 1;
}

// Flip cell (r, c) and its orthogonal neighbors in mask
void flip(uint16_t mask[], int R, int C, int r, int c) {
    for (int d = 0; d < 5; ++d) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr >= 0 && nr < R && nc >= 0 && nc < C) {
            mask[nr] ^= (1 << nc);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    while (true) {
        int R, C;
        cin >> R >> C;
        if (R == 0 && C == 0) break;

        string line;
        uint16_t board[MAXN] = {0};
        for (int i = 0; i < R; ++i) {
            cin >> line;
            uint16_t row = 0;
            for (int j = 0; j < C; ++j) {
                if (line[j] == 'X') row |= (1 << j);
            }
            board[i] = row;
        }
        // Read the blank line after each map
        getline(cin, line);

        int min_taps = INT_MAX;
        // Try all possible tap patterns for the first row
        for (int first = 0; first < (1 << C); ++first) {
            uint16_t mask[MAXN];
            memcpy(mask, board, sizeof(board));
            int taps = 0;
            // Apply taps for the first row
            for (int j = 0; j < C; ++j) {
                if ((first >> j) & 1) {
                    flip(mask, R, C, 0, j);
                    ++taps;
                }
            }
            // For each subsequent row, tap where previous row is black
            for (int i = 1; i < R; ++i) {
                for (int j = 0; j < C; ++j) {
                    if (getbit(mask, i - 1, j)) {
                        flip(mask, R, C, i, j);
                        ++taps;
                    }
                }
            }
            // Check if last row is all white
            if (mask[R - 1] == 0) {
                if (taps < min_taps) min_taps = taps;
            }
        }
        if (min_taps == INT_MAX) {
            cout << "Damaged billboard." << '\n';
        } else {
            cout << "You have to tap " << min_taps << " tiles." << '\n';
        }
    }
    return 0;
}
