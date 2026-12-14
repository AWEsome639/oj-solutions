#include <bits/stdc++.h>
using namespace std;
// LOJ 3454 「COCI 2020.12」Selotejp
// Colour every closed window '#' with H (covered by a horizontal tape) or V
// (vertical tape).  Optimal tapes are exactly the maximal runs of one colour, so
//   answer = min over colourings of (# H-runs in rows + # V-runs in columns).
// A run starts at a cell whose left (resp. upper) neighbour is not '#' or has
// the other colour, hence the energy is a sum of unary terms on the first
// column / first row plus pairwise terms
//   horizontal: 1 if left=V and right=H      vertical: 1 if up=H and down=V.
// Both pairwise terms are submodular, so the minimum is an s-t min cut:
//   label H <-> source side, V <-> sink side, energy = cut capacity.
struct Dinic {
    struct E { int to, cap, rev; };
    vector<vector<E> > g;
    vector<int> level, it;
    Dinic(int n) : g(n), level(n), it(n) {}
    void add(int u, int v, int c) {
        E a; a.to = v; a.cap = c; a.rev = (int)g[v].size(); g[u].push_back(a);
        E b; b.to = u; b.cap = 0; b.rev = (int)g[u].size() - 1; g[v].push_back(b);
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q; q.push(s); level[s] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (size_t i = 0; i < g[u].size(); i++) {
                E &e = g[u][i];
                if (e.cap > 0 && level[e.to] < 0) { level[e.to] = level[u] + 1; q.push(e.to); }
            }
        }
        return level[t] >= 0;
    }
    int dfs(int u, int t, int f) {
        if (u == t) return f;
        for (int &i = it[u]; i < (int)g[u].size(); i++) {
            E &e = g[u][i];
            if (e.cap > 0 && level[e.to] == level[u] + 1) {
                int d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) { e.cap -= d; g[e.to][e.rev].cap += d; return d; }
            }
        }
        return 0;
    }
    long long run(int s, int t) {
        long long f = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            int d;
            while ((d = dfs(s, t, 1 << 29)) > 0) f += d;
        }
        return f;
    }
};
int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<string> g(n);
    for (int i = 0; i < n; i++) { char buf[64]; if (scanf("%63s", buf) != 1) return 0; g[i] = buf; }
    vector<vector<int> > id(n, vector<int>(m, -1));
    int cnt = 0;
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) if (g[i][j] == '#') id[i][j] = cnt++;
    if (cnt == 0) { printf("0\n"); return 0; }
    const int S = 0, T = 1, off = 2;
    Dinic din(cnt + 2);
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) {
        if (id[i][j] < 0) continue;
        int u = off + id[i][j];
        if (j == 0 || g[i][j - 1] != '#') din.add(u, T, 1);   // H starts a tape (no "left" neighbour)
        if (i == 0 || g[i - 1][j] != '#') din.add(S, u, 1);   // V starts a tape (no "upper" neighbour)
        if (j + 1 < m && id[i][j + 1] >= 0) din.add(off + id[i][j + 1], u, 1); // left V, right H
        if (i + 1 < n && id[i + 1][j] >= 0) din.add(u, off + id[i + 1][j], 1); // up H, down V
    }
    printf("%lld\n", din.run(S, T));
    return 0;
}
