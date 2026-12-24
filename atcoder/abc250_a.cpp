#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int H, W, R, C;
    cin >> H >> W >> R >> C;

    // Directions: up, down, left, right
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    int cnt = 0;
    for (int d = 0; d < 4; ++d) {
        int nr = R + dr[d];
        int nc = C + dc[d];
        // Check if the neighbor is inside the grid
        if (nr >= 1 && nr <= H && nc >= 1 && nc <= W) {
            cnt++;
        }
    }
    cout << cnt << endl;
    return 0;
}
