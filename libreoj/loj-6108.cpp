#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge { int to, rev; int cap; };
    vector<vector<Edge>> g;
    vector<int> level, it;
    Dinic(int n) : g(n), level(n), it(n) {}
    void addEdge(int a, int b, int cap) {
        g[a].push_back({b, (int)g[b].size(), cap});
        g[b].push_back({a, (int)g[a].size() - 1, 0});
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto &e : g[u]) {
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }
    int dfs(int u, int t, int f) {
        if (u == t) return f;
        for (int &i = it[u]; i < (int)g[u].size(); ++i) {
            Edge &e = g[u][i];
            if (e.cap > 0 && level[e.to] == level[u] + 1) {
                int d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }
    int maxFlow(int s, int t) {
        int flow = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            int f;
            while ((f = dfs(s, t, INT_MAX)) > 0) flow += f;
        }
        return flow;
    }
};

int n, m, k;
vector<pair<int,int>> edges;

bool feasible(int T) {
    int nodes = 1 + (T + 1) * n + 1;
    int S = 0, sink = nodes - 1;
    Dinic dinic(nodes);
    auto id = [&](int v, int t) { return 1 + t * n + (v - 1); };
    dinic.addEdge(S, id(1, 0), k);
    for (auto &e : edges) {
        int u = e.first, v = e.second;
        for (int t = 0; t < T; ++t)
            dinic.addEdge(id(u, t), id(v, t + 1), 1);
    }
    for (int t = 0; t < T; ++t)
        dinic.addEdge(id(n, t), id(n, t + 1), k);
    for (int t = 0; t <= T; ++t)
        dinic.addEdge(id(n, t), sink, k);
    return dinic.maxFlow(S, sink) >= k;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> k;
    edges.resize(m);
    for (int i = 0; i < m; ++i) cin >> edges[i].first >> edges[i].second;

    int high = n + k + 5;
    if (!feasible(high)) {
        cout << -1 << '\n';
        return 0;
    }
    int lo = 0, hi = high;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (feasible(mid)) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << '\n';
    return 0;
}
// Time: O((n+k) * flow), Memory: O((n+k)n)
