#include <bits/stdc++.h>
using namespace std;

int dr[] = {0, -1, 1, 0, 0};
int dc[] = {0, 0, 0, -1, 1};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int M, N;
    while (cin >> M >> N) {
        if (M == 0 && N == 0) break;
        vector<string> g(M);
        int ar = -1, ac = -1, br = -1, bc = -1;
        for (int i = 0; i < M; ++i) {
            cin >> g[i];
            for (int j = 0; j < N; ++j) {
                if (g[i][j] == 'a') { ar = i; ac = j; }
                else if (g[i][j] == 'b') { br = i; bc = j; }
            }
        }
        int K = M * N;
        auto id = [&](int r, int c) { return r * N + c; };
        int s = id(ar, ac), t = id(br, bc);

        vector<vector<int>> dist(K, vector<int>(K, -1));
        queue<pair<int,int>> q;
        dist[s][t] = 0;
        q.push({s, t});

        auto ok = [&](int r, int c) {
            return r >= 0 && r < M && c >= 0 && c < N && g[r][c] != '#';
        };

        int ans = -1;
        while (!q.empty()) {
            auto [x, y] = q.front(); q.pop();
            int xr = x / N, xc = x % N, yr = y / N, yc = y % N;
            if (x == t && y == s) { ans = dist[x][y]; break; }
            for (int da = 0; da < 5; ++da) {
                int nxr = xr + dr[da], nxc = xc + dc[da];
                if (!ok(nxr, nxc)) continue;
                for (int db = 0; db < 5; ++db) {
                    int nyr = yr + dr[db], nyc = yc + dc[db];
                    if (!ok(nyr, nyc)) continue;
                    int na = id(nxr, nxc), nb = id(nyr, nyc);
                    if (na == nb) continue;                 // same cell
                    if (na == y && nb == x) continue;       // swap / cross over
                    if (dist[na][nb] != -1) continue;
                    dist[na][nb] = dist[x][y] + 1;
                    q.push({na, nb});
                }
            }
        }

        if (ans == -1) cout << "IMPOSSIBLE\n";
        else cout << ans << "\n";
    }
    return 0;
}
