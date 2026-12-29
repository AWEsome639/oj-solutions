// LOJ 4866 「PA 2025」Teleport
// 无向连通无权图，加一条权 0 的边，最小化加边后的直径。
// 二分答案 L：是否存在 (u,v) 使任意点对 s,t 的新距离 <= L。
// 坏点对 (新距离 >= L+1) 当且仅当三者同时成立：
//   d[s][t] >= L+1
//   d[s][u]+d[v][t] >= L+1
//   d[s][v]+d[u][t] >= L+1
// f[x][i] = { t : d[x][t] >= i }，bitset 求交。
#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> d;
vector<vector<bitset<405>>> F; // F[x][i]

bool check(int L) {
    for (int u = 0; u < n; ++u) {
        for (int v = u + 1; v < n; ++v) {
            bool ok = true;
            for (int s = 0; s < n; ++s) {
                int a = max(0, L + 1 - d[s][u]);
                int b = max(0, L + 1 - d[s][v]);
                if ((F[s][L + 1] & F[v][a] & F[u][b]).any()) {
                    ok = false;
                    break;
                }
            }
            if (ok) return true;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        cin >> n;
        vector<string> g(n);
        for (int i = 0; i < n; ++i) cin >> g[i];
        d.assign(n, vector<int>(n, -1));
        for (int s = 0; s < n; ++s) {
            queue<int> q;
            d[s][s] = 0;
            q.push(s);
            while (!q.empty()) {
                int x = q.front(); q.pop();
                for (int y = 0; y < n; ++y) {
                    if (g[x][y] == '1' && d[s][y] == -1) {
                        d[s][y] = d[s][x] + 1;
                        q.push(y);
                    }
                }
            }
        }
        int diam = 0;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                diam = max(diam, d[i][j]);

        F.assign(n, vector<bitset<405>>(n + 2));
        for (int x = 0; x < n; ++x) {
            for (int t = 0; t < n; ++t) {
                F[x][0].set(t); // dist(x,t) >= 0 恒成立
                int dd = d[x][t];
                for (int i = 1; i <= dd; ++i) F[x][i].set(t);
            }
        }

        int lo = 0, hi = diam;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if (check(mid)) hi = mid;
            else lo = mid + 1;
        }
        cout << lo << '\n';
    }
    return 0;
}
