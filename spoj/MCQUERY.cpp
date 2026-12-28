#include <bits/stdc++.h>
using namespace std;
struct Dinic {
    struct E { int to, rev; long long cap; };
    int n;
    vector<vector<E>> g;
    vector<int> level, it;
    Dinic(int n) : n(n), g(n), level(n), it(n) {}
    void addUndir(int u, int v, long long c) {
        if (u == v) return;
        E a{v, (int)g[v].size(), c};
        E b{u, (int)g[u].size(), c};
        g[u].push_back(a);
        g[v].push_back(b);
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q; q.push(s); level[s] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto& e : g[u]) if (e.cap > 0 && level[e.to] < 0) {
                level[e.to] = level[u] + 1;
                q.push(e.to);
            }
        }
        return level[t] >= 0;
    }
    long long dfs(int u, int t, long long f) {
        if (u == t) return f;
        for (int& i = it[u]; i < (int)g[u].size(); i++) {
            E& e = g[u][i];
            if (e.cap > 0 && level[e.to] == level[u] + 1) {
                long long got = dfs(e.to, t, min(f, e.cap));
                if (got > 0) {
                    e.cap -= got;
                    g[e.to][e.rev].cap += got;
                    return got;
                }
            }
        }
        return 0;
    }
    long long maxflow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (true) {
                long long f = dfs(s, t, (long long)4e18);
                if (!f) break;
                flow += f;
            }
        }
        return flow;
    }
};
struct DSU {
    vector<int> p;
    vector<long long> sz;
    DSU(int n) : p(n), sz(n, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    long long unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return 0;
        if (sz[a] < sz[b]) swap(a, b);
        long long delta = sz[a] * sz[b]; // C(a+b,2)-C(a,2)-C(b,2) = a*b
        p[b] = a; sz[a] += sz[b];
        return delta;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; tc++) {
        int n, m;
        cin >> n >> m;
        struct Edge { int u, v; long long c; };
        vector<Edge> edges(m);
        for (int i = 0; i < m; i++) {
            cin >> edges[i].u >> edges[i].v >> edges[i].c;
            --edges[i].u; --edges[i].v;
        }
        vector<int> par(n, 0);
        vector<long long> cutVal(n, 0);
        for (int s = 1; s < n; s++) {
            int t = par[s];
            Dinic din(n);
            for (auto& e : edges) din.addUndir(e.u, e.v, e.c);
            long long f = din.maxflow(s, t);
            vector<char> reach(n, 0);
            for (int i = 0; i < n; i++) if (din.level[i] >= 0) reach[i] = 1;
            cutVal[s] = f;
            for (int i = s + 1; i < n; i++) {
                if (par[i] == t && reach[i]) par[i] = s;
            }
            if (reach[par[t]]) {
                par[s] = par[t];
                par[t] = s;
                cutVal[s] = cutVal[t];
                cutVal[t] = f;
            }
        }
        vector<pair<long long, pair<int,int>>> te;
        for (int i = 1; i < n; i++) te.push_back({cutVal[i], {i, par[i]}});
        sort(te.begin(), te.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        int q; cin >> q;
        vector<pair<long long,int>> qs(q);
        for (int i = 0; i < q; i++) { long long x; cin >> x; qs[i] = {x, i}; }
        sort(qs.begin(), qs.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        DSU dsu(n);
        long long totalPairs = 1LL * n * (n - 1) / 2;
        long long greaterPairs = 0;
        size_t ei = 0;
        vector<long long> ans(q);
        for (auto& qu : qs) {
            long long x = qu.first;
            while (ei < te.size() && te[ei].first > x) {
                int u = te[ei].second.first, v = te[ei].second.second;
                greaterPairs += dsu.unite(u, v);
                ei++;
            }
            ans[qu.second] = totalPairs - greaterPairs;
        }
        if (tc > 0) cout << '\n';
        for (int i = 0; i < q; i++) cout << ans[i] << '\n';
    }
    return 0;
}
