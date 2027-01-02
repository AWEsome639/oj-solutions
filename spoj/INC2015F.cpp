#include <iostream>
#include <vector>
#include <string>
using namespace std;

// INC2015F Pointers: relabel grid arrows so every cell lies on a directed cycle.
// Each cell must point to an in-grid neighbour; choosing a bijection
// (perfect matching) from left cells to right cells gives a permutation,
// whose components are exactly the required cycles. Minimise the number of
// arrows that differ from the original arrow.

static const long long INF = 1e12;

long long minMatching(const vector<vector<long long>>& c, int n) {
    vector<long long> u(n + 1, 0), v(n + 1, 0), p(n + 1, 0), way(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        p[0] = i;
        vector<long long> minv(n + 1, INF);
        vector<char> used(n + 1, 0);
        int j0 = 0;
        do {
            used[j0] = 1;
            int i0 = p[j0], j1 = -1;
            long long delta = INF;
            for (int j = 1; j <= n; j++) if (!used[j]) {
                long long cur = c[i0 - 1][j - 1] - u[i0] - v[j];
                if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                if (minv[j] < delta) { delta = minv[j]; j1 = j; }
            }
            if (j1 == -1) return INF;
            for (int j = 0; j <= n; j++) {
                if (used[j]) { u[p[j]] += delta; v[j] -= delta; }
                else minv[j] -= delta;
            }
            j0 = j1;
        } while (p[j0] != 0);
        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0);
    }
    long long cost = 0;
    for (int j = 1; j <= n; j++) {
        int i = p[j] - 1;
        if (c[i][j - 1] >= INF) return INF;
        cost += c[i][j - 1];
    }
    return cost;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    const int dr[4] = {-1, 0, 0, 1};
    const int dc[4] = {0, 1, -1, 0};
    const char ch[4] = {'^', '>', '<', 'v'};
    for (int tc = 1; tc <= T; tc++) {
        int R, C;
        cin >> R >> C;
        vector<string> g(R);
        for (int r = 0; r < R; r++) cin >> g[r];
        int n = R * C;
        vector<vector<long long>> c(n, vector<long long>(n, INF));
        auto idx = [&](int r, int cc) { return r * C + cc; };
        for (int r = 0; r < R; r++) for (int cc = 0; cc < C; cc++) {
            int u = idx(r, cc);
            int target = -1;
            for (int d = 0; d < 4; d++) if (g[r][cc] == ch[d]) {
                int nr = r + dr[d], nc = cc + dc[d];
                if (nr >= 0 && nr < R && nc >= 0 && nc < C) target = idx(nr, nc);
            }
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = cc + dc[d];
                if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                int v = idx(nr, nc);
                c[u][v] = (v == target ? 0 : 1);
            }
        }
        long long ans = minMatching(c, n);
        cout << "Case #" << tc << ": ";
        if (ans >= INF) cout << -1 << "\n";
        else cout << ans << "\n";
    }
    return 0;
}
