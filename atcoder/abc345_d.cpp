#include <bits/stdc++.h>
using namespace std;

// Structure to represent a tile with its dimensions
struct Tile {
    int a, b;
};

// Grid size and tiles
int N, H, W;
vector<Tile> tiles;

// Grid to mark covered cells
int grid[10][10];

// Used tiles
bool used[7];

// Try to place tiles recursively
bool dfs(int filled) {
    // If all cells are filled, return true
    if (filled == H * W) return true;

    // Find the first empty cell (row, col)
    int r = -1, c = -1;
    for (int i = 0; i < H && r == -1; ++i) {
        for (int j = 0; j < W; ++j) {
            if (grid[i][j] == 0) {
                r = i;
                c = j;
                break;
            }
        }
    }
    if (r == -1) return false; // Should not happen

    // Try each unused tile
    for (int t = 0; t < N; ++t) {
        if (used[t]) continue;
        // Try both orientations
        for (int rot = 0; rot < 2; ++rot) {
            int h = (rot == 0 ? tiles[t].a : tiles[t].b);
            int w = (rot == 0 ? tiles[t].b : tiles[t].a);
            // Try to place at (r, c)
            if (r + h > H || c + w > W) continue;
            bool can_place = true;
            for (int i = 0; i < h && can_place; ++i) {
                for (int j = 0; j < w; ++j) {
                    if (grid[r + i][c + j]) {
                        can_place = false;
                        break;
                    }
                }
            }
            if (!can_place) continue;
            // Place the tile
            for (int i = 0; i < h; ++i)
                for (int j = 0; j < w; ++j)
                    grid[r + i][c + j] = 1;
            used[t] = true;
            if (dfs(filled + h * w)) return true;
            // Backtrack
            for (int i = 0; i < h; ++i)
                for (int j = 0; j < w; ++j)
                    grid[r + i][c + j] = 0;
            used[t] = false;
        }
    }
    return false;
}

int main() {
    // Input
    cin >> N >> H >> W;
    tiles.resize(N);
    int total_tile_area = 0;
    for (int i = 0; i < N; ++i) {
        cin >> tiles[i].a >> tiles[i].b;
        total_tile_area += tiles[i].a * tiles[i].b;
    }
    // Quick check: if total area of all tiles < grid area, impossible
    if (total_tile_area < H * W) {
        cout << "No" << endl;
        return 0;
    }
    // Try to fill the grid
    memset(grid, 0, sizeof(grid));
    memset(used, 0, sizeof(used));
    if (dfs(0)) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
