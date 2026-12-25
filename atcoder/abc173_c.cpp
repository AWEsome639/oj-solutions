#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Input variables
    int H, W, K;
    cin >> H >> W >> K;
    vector<string> grid(H);
    for (int i = 0; i < H; ++i) {
        cin >> grid[i];
    }

    int ans = 0;
    // Enumerate all subsets of rows (bitmask)
    for (int row_mask = 0; row_mask < (1 << H); ++row_mask) {
        // Enumerate all subsets of columns (bitmask)
        for (int col_mask = 0; col_mask < (1 << W); ++col_mask) {
            int cnt = 0;
            // Count black squares not painted red
            for (int i = 0; i < H; ++i) {
                if (row_mask & (1 << i)) continue; // row painted
                for (int j = 0; j < W; ++j) {
                    if (col_mask & (1 << j)) continue; // column painted
                    if (grid[i][j] == '#') ++cnt;
                }
            }
            if (cnt == K) ++ans;
        }
    }
    cout << ans << endl;
    return 0;
}
