#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
int w, h;
vector<string> grid;
int sx, sy;
int dx[4] = {1, -1, 0, 0};
int dy[4] = {0, 0, 1, -1};

int bfs(int sx, int sy, int tx, int ty) {
    vector<vector<int>> dist(h, vector<int>(w, -1));
    queue<pair<int,int>> q;
    q.push({sx, sy});
    dist[sy][sx] = 0;
    while (!q.empty()) {
        auto p = q.front(); q.pop();
        int x = p.first, y = p.second;
        if (x == tx && y == ty) return dist[y][x];
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx >= w || ny < 0 || ny >= h) continue;
            if (grid[ny][nx] == 'x') continue;
            if (dist[ny][nx] != -1) continue;
            dist[ny][nx] = dist[y][x] + 1;
            q.push({nx, ny});
        }
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> w >> h) {
        if (w == 0 && h == 0) break;
        grid.resize(h);
        vector<pair<int,int>> dirty;
        for (int y = 0; y < h; y++) {
            cin >> grid[y];
            for (int x = 0; x < w; x++) {
                if (grid[y][x] == 'o') {
                    sx = x; sy = y;
                } else if (grid[y][x] == '*') {
                    dirty.push_back({x, y});
                }
            }
        }
        int n = (int)dirty.size();
        if (n == 0) {
            cout << 0 << "\n";
            continue;
        }
        vector<vector<int>> dist(n, vector<int>(n, INF));
        vector<int> startDist(n, INF);
        bool ok = true;
        for (int i = 0; i < n; i++) {
            int d = bfs(sx, sy, dirty[i].first, dirty[i].second);
            if (d == -1) {
                ok = false;
                break;
            }
            startDist[i] = d;
        }
        if (!ok) {
            cout << -1 << "\n";
            continue;
        }
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int d = bfs(dirty[i].first, dirty[i].second, dirty[j].first, dirty[j].second);
                if (d == -1) {
                    ok = false;
                    break;
                }
                dist[i][j] = dist[j][i] = d;
            }
            if (!ok) break;
        }
        if (!ok) {
            cout << -1 << "\n";
            continue;
        }
        int full = 1 << n;
        vector<vector<int>> dp(full, vector<int>(n, INF));
        for (int i = 0; i < n; i++) {
            dp[1 << i][i] = startDist[i];
        }
        for (int mask = 1; mask < full; mask++) {
            for (int i = 0; i < n; i++) {
                if (!(mask & (1 << i))) continue;
                if (dp[mask][i] == INF) continue;
                for (int j = 0; j < n; j++) {
                    if (mask & (1 << j)) continue;
                    int nmask = mask | (1 << j);
                    dp[nmask][j] = min(dp[nmask][j], dp[mask][i] + dist[i][j]);
                }
            }
        }
        int ans = INF;
        for (int i = 0; i < n; i++) {
            ans = min(ans, dp[full - 1][i]);
        }
        cout << ans << "\n";
    }
    return 0;
}
