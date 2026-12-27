#include <bits/stdc++.h>
using namespace std;

// Directions: up, down, left, right
const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

int N;
int grid[105][105];

bool bfs(int low, int high) {
    if (grid[0][0] < low || grid[0][0] > high) return false;
    queue<pair<int, int>> q;
    bool vis[105][105] = {};
    q.push({0, 0});
    vis[0][0] = true;
    while (!q.empty()) {
        int x = q.front().first, y = q.front().second;
        q.pop();
        if (x == N-1 && y == N-1) return true;
        for (int d = 0; d < 4; ++d) {
            int nx = x + dx[d], ny = y + dy[d];
            if (nx >= 0 && nx < N && ny >= 0 && ny < N && !vis[nx][ny]) {
                int h = grid[nx][ny];
                if (h >= low && h <= high) {
                    vis[nx][ny] = true;
                    q.push({nx, ny});
                }
            }
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> N;
    int minH = 110, maxH = 0;
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j) {
            cin >> grid[i][j];
            minH = min(minH, grid[i][j]);
            maxH = max(maxH, grid[i][j]);
        }

    int ans = 110;
    for (int diff = 0; diff <= maxH - minH; ++diff) {
        // Try all possible [low, high] with high-low=diff
        for (int low = minH; low + diff <= maxH; ++low) {
            int high = low + diff;
            if (bfs(low, high)) {
                ans = diff;
                cout << ans << '\n';
                return 0;
            }
        }
    }
    return 0;
}
