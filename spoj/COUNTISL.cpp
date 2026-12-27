#include <bits/stdc++.h>
using namespace std;

// 8 directions: up, down, left, right, and 4 diagonals
const int dx[8] = {-1,-1,-1, 0, 0, 1, 1, 1};
const int dy[8] = {-1, 0, 1,-1, 1,-1, 0, 1};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<string> grid(n);
        for (int i = 0; i < n; ++i) {
            cin >> grid[i];
        }
        vector<vector<bool>> vis(n, vector<bool>(m, false));
        int islands = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (!vis[i][j] && grid[i][j] == '#') {
                    // Start BFS from (i, j)
                    queue<pair<int,int>> q;
                    q.push({i, j});
                    vis[i][j] = true;
                    while (!q.empty()) {
                        int x = q.front().first, y = q.front().second;
                        q.pop();
                        for (int d = 0; d < 8; ++d) {
                            int nx = x + dx[d], ny = y + dy[d];
                            if (nx >= 0 && nx < n && ny >= 0 && ny < m) {
                                if (!vis[nx][ny] && grid[nx][ny] == '#') {
                                    vis[nx][ny] = true;
                                    q.push({nx, ny});
                                }
                            }
                        }
                    }
                    ++islands;
                }
            }
        }
        cout << islands << '\n';
    }
    return 0;
}
