#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        int H, W;
        scanf("%d %d", &H, &W);
        vector<string> g(H);
        for (int i = 0; i < H; ++i) {
            char buf[64];
            scanf("%s", buf);
            g[i] = buf;
        }
        vector<pair<int,int>> starts, safe;
        vector<pair<int,int>> tunnel[26];
        for (int r = 0; r < H; ++r)
            for (int c = 0; c < W; ++c) {
                char ch = g[r][c];
                if (ch == 'A' || ch == 'B' || ch == 'C') starts.push_back({r,c});
                else if (ch == '#') safe.push_back({r,c});
                else if (ch >= 'E' && ch <= 'Z') tunnel[ch - 'E'].push_back({r,c});
            }
        const int INF = 1e9;
        auto bfs = [&](pair<int,int> src) -> int {
            vector<vector<int>> dist(H, vector<int>(W, -1));
            queue<pair<int,int>> q;
            dist[src.first][src.second] = 0;
            q.push(src);
            while (!q.empty()) {
                auto [r,c] = q.front(); q.pop();
                int d = dist[r][c];
                char ch = g[r][c];
                if (ch >= 'E' && ch <= 'Z') {
                    int id = ch - 'E';
                    for (auto &p : tunnel[id]) {
                        if (dist[p.first][p.second] == -1) {
                            dist[p.first][p.second] = d + 1;
                            q.push(p);
                        }
                    }
                }
                for (int dr = -1; dr <= 1; ++dr)
                    for (int dc = -1; dc <= 1; ++dc) {
                        if (dr == 0 && dc == 0) continue;
                        int nr = r + dr, nc = c + dc;
                        if (nr < 0 || nr >= H || nc < 0 || nc >= W) continue;
                        if (g[nr][nc] == 'D' || dist[nr][nc] != -1) continue;
                        dist[nr][nc] = d + 1;
                        q.push({nr,nc});
                    }
            }
            int best = INF;
            for (auto &p : safe)
                if (dist[p.first][p.second] != -1)
                    best = min(best, dist[p.first][p.second]);
            return best;
        };
        int ans = 0;
        bool ok = !starts.empty() && !safe.empty();
        for (auto &s : starts) {
            int d = bfs(s);
            if (d >= INF) { ok = false; break; }
            ans = max(ans, d);
        }
        if (!ok) printf("Case %d: impossible\n", tc);
        else printf("Case %d: %d\n", tc, ans);
    }
    return 0;
}
