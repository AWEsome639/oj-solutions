#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int m, n;
vector<string> g;

const int dr[4] = {-1, 1, 0, 0};
const int dc[4] = {0, 0, -1, 1};

bool inside(int r, int c) {
    return r >= 0 && r < m && c >= 0 && c < n;
}

vector<vector<int>> bfs(int sr, int sc) {
    vector<vector<int>> dist(m, vector<int>(n, -1));
    if (sr < 0 || sr >= m || sc < 0 || sc >= n) return dist;
    if (g[sr][sc] == '#') return dist;
    queue<pair<int,int>> q;
    dist[sr][sc] = 0;
    q.push({sr, sc});
    while (!q.empty()) {
        pair<int,int> cur = q.front(); q.pop();
        int r = cur.first, c = cur.second;
        for (int k = 0; k < 4; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (inside(nr, nc) && g[nr][nc] != '#' && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
    }
    return dist;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Tc;
    cin >> Tc;
    while (Tc--) {
        cin >> m >> n;
        g.assign(m, "");
        int tr = -1, tc = -1, wr = -1, wc = -1;
        vector<pair<int,int>> choc;
        for (int i = 0; i < m; ++i) {
            cin >> g[i];
            for (int j = 0; j < n; ++j) {
                if (g[i][j] == 'T') { tr = i; tc = j; }
                else if (g[i][j] == 'W') { wr = i; wc = j; }
                else if (g[i][j] == 'C') { choc.push_back({i, j}); }
            }
        }

        int K = (int)choc.size();
        // points: 0 = T, 1..K = chocolates, K+1 = W
        vector<pair<int,int>> pts;
        pts.push_back({tr, tc});
        for (int i = 0; i < K; ++i) pts.push_back(choc[i]);
        pts.push_back({wr, wc});
        int P = K + 2;

        vector<vector<int>> d(P, vector<int>(P, -1));
        for (int i = 0; i < P; ++i) {
            vector<vector<int>> dist = bfs(pts[i].first, pts[i].second);
            for (int j = 0; j < P; ++j) {
                d[i][j] = dist[pts[j].first][pts[j].second];
            }
        }

        const int INF = 1e9;
        int ans = INF;

        if (K == 0) {
            ans = (d[0][1] >= 0) ? d[0][1] : INF;
        } else {
            vector<vector<int>> dp(1 << K, vector<int>(K, INF));
            for (int i = 0; i < K; ++i) {
                if (d[0][1 + i] >= 0) dp[1 << i][i] = d[0][1 + i];
            }
            for (int mask = 0; mask < (1 << K); ++mask) {
                for (int i = 0; i < K; ++i) {
                    if (!(mask & (1 << i)) || dp[mask][i] == INF) continue;
                    for (int j = 0; j < K; ++j) {
                        if (mask & (1 << j)) continue;
                        if (d[1 + i][1 + j] < 0) continue;
                        int nm = mask | (1 << j);
                        dp[nm][j] = min(dp[nm][j], dp[mask][i] + d[1 + i][1 + j]);
                    }
                }
            }
            int full = (1 << K) - 1;
            for (int i = 0; i < K; ++i) {
                if (dp[full][i] < INF && d[1 + i][P - 1] >= 0) {
                    ans = min(ans, dp[full][i] + d[1 + i][P - 1]);
                }
            }
        }

        if (ans >= INF) cout << "Mission Failed!\n";
        else cout << ans << "\n";
    }
    return 0;
}
