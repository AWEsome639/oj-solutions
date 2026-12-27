#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> h(n, vector<int>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> h[i][j];
        }
    }

    vector<vector<bool>> vis(n, vector<bool>(n, false));
    int peaks = 0, valleys = 0;

    int dx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int dy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (vis[i][j]) continue;

            // BFS to collect component
            vector<pair<int,int>> comp;
            queue<pair<int,int>> q;
            q.push({i, j});
            vis[i][j] = true;
            int val = h[i][j];

            while (!q.empty()) {
                auto [x, y] = q.front(); q.pop();
                comp.push_back({x, y});
                for (int d = 0; d < 8; ++d) {
                    int nx = x + dx[d];
                    int ny = y + dy[d];
                    if (nx < 0 || nx >= n || ny < 0 || ny >= n) continue;
                    if (!vis[nx][ny] && h[nx][ny] == val) {
                        vis[nx][ny] = true;
                        q.push({nx, ny});
                    }
                }
            }

            bool is_peak = true;
            bool is_valley = true;

            for (auto [x, y] : comp) {
                for (int d = 0; d < 8; ++d) {
                    int nx = x + dx[d];
                    int ny = y + dy[d];
                    if (nx < 0 || nx >= n || ny < 0 || ny >= n) continue;
                    if (h[nx][ny] > val) is_peak = false;
                    if (h[nx][ny] < val) is_valley = false;
                }
            }

            if (is_peak) peaks++;
            if (is_valley) valleys++;
        }
    }

    cout << peaks << " " << valleys << "\n";
    return 0;
}
