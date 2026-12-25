#include <bits/stdc++.h>
using namespace std;

// Directions: 0=up, 1=right, 2=down, 3=left
const int dx[4] = {-1, 0, 1, 0};
const int dy[4] = {0, 1, 0, -1};

int main() {
    int H, W, N;
    cin >> H >> W >> N;
    vector<vector<bool>> grid(H, vector<bool>(W, false)); // false=white, true=black

    int x = 0, y = 0, dir = 0; // start at (0,0), facing up (0)
    for (int step = 0; step < N; ++step) {
        if (!grid[x][y]) {
            // White: paint black, turn right
            grid[x][y] = true;
            dir = (dir + 1) % 4;
        } else {
            // Black: paint white, turn left
            grid[x][y] = false;
            dir = (dir + 3) % 4;
        }
        // Move forward (toroidal)
        x = (x + dx[dir] + H) % H;
        y = (y + dy[dir] + W) % W;
    }

    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cout << (grid[i][j] ? '#' : '.');
        }
        cout << '\n';
    }
    return 0;
}
