#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v;
    long double w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<Edge> edges;
    edges.reserve(m);
    vector<vector<int>> g(n), rg(n);

    for (int i = 0; i < m; ++i) {
        int u, v;
        long double w;
        cin >> u >> v >> w;
        --u;
        --v;
        edges.push_back({u, v, w});
        g[u].push_back(v);
        rg[v].push_back(u);
    }

    // Find the unique source SCC. Its vertices can reach every vertex.
    vector<char> vis(n, 0);
    vector<int> order;
    order.reserve(n);

    function<void(int)> dfs1 = [&](int u) {
        vis[u] = 1;
        for (int v : g[u]) {
            if (!vis[v]) dfs1(v);
        }
        order.push_back(u);
    };

    for (int i = 0; i < n; ++i) {
        if (!vis[i]) dfs1(i);
    }

    vector<int> comp(n, -1);
    int cc = 0;

    function<void(int, int)> dfs2 = [&](int u, int c) {
        comp[u] = c;
        for (int v : rg[u]) {
            if (comp[v] == -1) dfs2(v, c);
        }
    };

    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        if (comp[u] == -1) {
            dfs2(u, cc);
            ++cc;
        }
    }

    vector<int> indeg(cc, 0);
    for (const Edge &e : edges) {
        if (comp[e.u] != comp[e.v]) {
            ++indeg[comp[e.v]];
        }
    }

    int srcComp = 0;
    for (int c = 0; c < cc; ++c) {
        if (indeg[c] == 0) {
            srcComp = c;
            break;
        }
    }

    int src = 0;
    for (int i = 0; i < n; ++i) {
        if (comp[i] == srcComp) {
            src = i;
            break;
        }
    }

    // Karp's minimum mean cycle algorithm.
    const long double INF = 1e100L;
    vector<long double> dp((size_t)(n + 1) * n, INF);
    dp[(size_t)src] = 0.0L;

    for (int k = 1; k <= n; ++k) {
        long double *prev = dp.data() + (size_t)(k - 1) * n;
        long double *cur = dp.data() + (size_t)k * n;

        for (const Edge &e : edges) {
            long double base = prev[e.u];
            if (base < INF * 0.5L) {
                long double cand = base + e.w;
                if (cand < cur[e.v]) cur[e.v] = cand;
            }
        }
    }

    long double ans = INF;
    const long double *last = dp.data() + (size_t)n * n;

    for (int v = 0; v < n; ++v) {
        if (last[v] >= INF * 0.5L) continue;

        long double best = -INF;
        for (int k = 0; k < n; ++k) {
            long double old = dp[(size_t)k * n + v];
            if (old < INF * 0.5L) {
                long double val = (last[v] - old) / (long double)(n - k);
                if (val > best) best = val;
            }
        }

        if (best > -INF * 0.5L && best < ans) ans = best;
    }

    if (ans > -1e-12L && ans < 1e-12L) ans = 0.0L;

    cout << fixed << setprecision(8) << ans << '\n';
    return 0;
}
