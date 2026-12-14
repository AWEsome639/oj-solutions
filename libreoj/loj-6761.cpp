#include <bits/stdc++.h>
using namespace std;

int n, m;
struct RawEdge { int u, v; long long w; };
vector<RawEdge> raw;

struct Dinic {
    struct E { int to; long long cap; int rev; };
    vector<vector<E>> g;
    vector<int> level, ptr;
    Dinic(int n) : g(n), level(n), ptr(n) {}
    void add(int u, int v, long long w) {
        g[u].push_back({v, w, (int)g[v].size()});
        g[v].push_back({u, w, (int)g[u].size() - 1});
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q; level[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (const E &e : g[u]) {
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }
    long long dfs(int u, int t, long long f) {
        if (u == t) return f;
        for (int &i = ptr[u]; i < (int)g[u].size(); i++) {
            E &e = g[u][i];
            if (e.cap > 0 && level[e.to] == level[u] + 1) {
                long long d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }
    long long maxflow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            fill(ptr.begin(), ptr.end(), 0);
            while (true) {
                long long f = dfs(s, t, LLONG_MAX);
                if (f == 0) break;
                flow += f;
            }
        }
        return flow;
    }
    vector<int> reachable(int s) {
        vector<int> vis(n, 0);
        queue<int> q; vis[s] = 1; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (const E &e : g[u])
                if (e.cap > 0 && !vis[e.to]) { vis[e.to] = 1; q.push(e.to); }
        }
        return vis;
    }
};

int main() {
    scanf("%d %d", &n, &m);
    for (int i = 0; i < m; i++) {
        int u, v; long long w;
        scanf("%d %d %lld", &u, &v, &w);
        if (u == v) continue;
        raw.push_back({u - 1, v - 1, w});
    }

    vector<int> parent(n, 0);
    vector<vector<pair<int, long long>>> tree(n);

    for (int s = 1; s < n; s++) {
        int t = parent[s];
        Dinic dinic(n);
        for (const RawEdge &e : raw) dinic.add(e.u, e.v, e.w);
        long long f = dinic.maxflow(s, t);
        tree[s].push_back({t, f});
        tree[t].push_back({s, f});
        vector<int> vis = dinic.reachable(s);
        for (int v = s + 1; v < n; v++)
            if (parent[v] == t && vis[v]) parent[v] = s;
    }

    vector<vector<long long>> mc(n, vector<long long>(n, 0));
    for (int src = 0; src < n; src++) {
        vector<long long> cur(n, LLONG_MAX);
        queue<int> q; q.push(src); cur[src] = LLONG_MAX; mc[src][src] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (const auto &pr : tree[u]) {
                int v = pr.first; long long w = pr.second;
                if (cur[v] == LLONG_MAX) {
                    cur[v] = min(cur[u], w);
                    mc[src][v] = cur[v];
                    q.push(v);
                }
            }
        }
    }

    int Q;
    scanf("%d", &Q);
    while (Q--) {
        int k; scanf("%d", &k);
        vector<int> pts(k);
        for (int i = 0; i < k; i++) { scanf("%d", &pts[i]); pts[i]--; }
        long long ans = 0;
        for (int i = 0; i < k; i++)
            for (int j = i + 1; j < k; j++) {
                long long c = mc[pts[i]][pts[j]];
                ans += c * c;
            }
        printf("%lld\n", 2 * ans);
    }
    return 0;
}
// Time: O(n * Dinic + Q*k^2), Memory: O(n^2 + m)
