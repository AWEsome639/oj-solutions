#include <bits/stdc++.h>
using namespace std;

// Dinic max flow, used to compute a minimum cut.
struct Dinic {
    struct Edge {
        int to;
        int cap;
        int flow;
    };
    int n;
    vector<Edge> edges;
    vector<vector<int> > g;
    vector<int> level;
    vector<int> iter;

    Dinic(int n) : n(n), g(n), level(n), iter(n) {}

    void addEdge(int u, int v, int c) {
        edges.push_back(Edge{v, c, 0});
        g[u].push_back((int)edges.size() - 1);
        edges.push_back(Edge{u, 0, 0});
        g[v].push_back((int)edges.size() - 1);
    }

    bool bfs(int s, int t) {
        for (int i = 0; i < n; ++i) level[i] = -1;
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (size_t k = 0; k < g[u].size(); ++k) {
                const Edge &e = edges[g[u][k]];
                if (e.cap - e.flow > 0 && level[e.to] < 0) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }

    int dfs(int u, int t, int f) {
        if (u == t) return f;
        for (int &i = iter[u]; i < (int)g[u].size(); ++i) {
            int id = g[u][i];
            Edge &e = edges[id];
            if (e.cap - e.flow > 0 && level[u] + 1 == level[e.to]) {
                int d = dfs(e.to, t, min(f, e.cap - e.flow));
                if (d > 0) {
                    e.flow += d;
                    edges[id ^ 1].flow -= d;
                    return d;
                }
            }
        }
        return 0;
    }

    long long maxflow(int s, int t) {
        long long res = 0;
        while (bfs(s, t)) {
            for (int i = 0; i < n; ++i) iter[i] = 0;
            int f;
            while ((f = dfs(s, t, INT_MAX)) > 0) res += f;
        }
        return res;
    }
};

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<vector<int> > a(n, vector<int>(m));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) scanf("%d", &a[i][j]);

    int cells = n * m;
    int S = cells;
    int T = cells + 1;
    const int INF = 1000000000;

    Dinic din(cells + 2);

    // A fence between two side-adjacent cells costs 1, so the edge between
    // them is undirected with capacity 1 (two directed edges of capacity 1).
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int u = i * m + j;
            if (i + 1 < n) {
                int v = (i + 1) * m + j;
                din.addEdge(u, v, 1);
                din.addEdge(v, u, 1);
            }
            if (j + 1 < m) {
                int v = i * m + j + 1;
                din.addEdge(u, v, 1);
                din.addEdge(v, u, 1);
            }
        }
    }

    // Wolf cells are tied to the source, sheep cells are tied to the sink,
    // both with infinite capacity so they can never be separated.
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int u = i * m + j;
            if (a[i][j] == 1) din.addEdge(S, u, INF);
            if (a[i][j] == 2) din.addEdge(u, T, INF);
        }
    }

    printf("%lld\n", din.maxflow(S, T));
    return 0;
}
