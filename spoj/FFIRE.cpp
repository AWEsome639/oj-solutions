#include <bits/stdc++.h>
using namespace std;

// Directions: up, down, left, right
const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

int main() {
    vector<string> grid(10);
    for (int i = 0; i < 10; ++i) {
        cin >> grid[i];
    }

    queue<pair<int, int>> q;
    int dist[10][10];
    memset(dist, -1, sizeof(dist));
    bool has_tree = false;

    // Initialize BFS queue with all burning trees
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (grid[i][j] == 'F') {
                dist[i][j] = 0;
                q.push({i, j});
            }
            if (grid[i][j] == 'T') {
                has_tree = true;
            }
        }
    }

    // No trees at all
    if (!has_tree) {
        cout << 0 << endl;
        return 0;
    }

    // Multi-source BFS
    while (!q.empty()) {
        int x = q.front().first, y = q.front().second;
        q.pop();
        for (int d = 0; d < 4; ++d) {
            int nx = x + dx[d], ny = y + dy[d];
            if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                if (grid[nx][ny] == 'T' && dist[nx][ny] == -1) {
                    dist[nx][ny] = dist[x][y] + 1;
                    q.push({nx, ny});
                }
            }
        }
    }

    int ans = 0;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (grid[i][j] == 'T') {
                if (dist[i][j] == -1) {
                    cout << -1 << endl;
                    return 0;
                }
                ans = max(ans, dist[i][j]);
            }
        }
    }
    cout << ans << endl;
    return 0;
}
