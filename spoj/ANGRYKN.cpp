#include <bits/stdc++.h>
using namespace std;

// Directions for knight moves
const int dx[8] = {1, 2, 2, 1, -1, -2, -2, -1};
const int dy[8] = {2, 1, -1, -2, -2, -1, 1, 2};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        vector<string> grid(n);
        for (int i = 0; i < n; ++i) {
            cin >> grid[i];
        }
        vector<vector<bool>> vis(n, vector<bool>(m, false));
        int components = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (grid[i][j] == '.' && !vis[i][j]) {
                    // Start BFS from (i, j)
                    queue<pair<int, int>> q;
                    q.push({i, j});
                    vis[i][j] = true;
                    while (!q.empty()) {
                        auto [x, y] = q.front(); q.pop();
                        for (int d = 0; d < 8; ++d) {
                            int nx = x + dx[d];
                            int ny = y + dy[d];
                            if (nx >= 0 && nx < n && ny >= 0 && ny < m) {
                                if (grid[nx][ny] == '.' && !vis[nx][ny]) {
                                    vis[nx][ny] = true;
                                    q.push({nx, ny});
                                }
                            }
                        }
                    }
                    ++components;
                }
            }
        }
        cout << components << '\n';
    }
    return 0;
}
