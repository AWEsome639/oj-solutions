#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge { int to, rev, cap; };
    int n;
    vector<vector<Edge> > g;
    vector<int> level, it;

    Dinic(int n) : n(n), g(n), level(n), it(n) {}

    void addEdge(int u, int v, int c) {
        Edge a; a.to = v; a.rev = (int)g[v].size(); a.cap = c;
        Edge b; b.to = u; b.rev = (int)g[u].size(); b.cap = 0;
        g[u].push_back(a);
        g[v].push_back(b);
    }

    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (size_t i = 0; i < g[u].size(); ++i) {
                const Edge &e = g[u][i];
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
                int d = dfs(e.to, t, f < e.cap ? f : e.cap);
                if (d > 0) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }

    int maxflow(int s, int t) {
        int flow = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            int f;
            while ((f = dfs(s, t, INT_MAX)) > 0) flow += f;
        }
        return flow;
    }
};

int main() {
    int k, n;
    if (scanf("%d %d", &k, &n) != 2) return 0;

    vector<int> need(k + 1);
    int total = 0;
    for (int i = 1; i <= k; ++i) {
        scanf("%d", &need[i]);
        total += need[i];
    }

    int S = 0;
    int T = k + n + 1;
    Dinic din(T + 1);

    for (int i = 1; i <= k; ++i) din.addEdge(S, i, need[i]);
    for (int j = 1; j <= n; ++j) din.addEdge(k + j, T, 1);

    // One problem's type list may repeat a type. Build at most one edge per
    // (type, problem) pair, otherwise flow can be read back from the wrong
    // parallel edge and the printed answer misses that problem.
    vector<int> seen(k + 1, 0);
    for (int j = 1; j <= n; ++j) {
        int p;
        scanf("%d", &p);
        for (int t = 0; t < p; ++t) {
            int type;
            scanf("%d", &type);
            if (type < 1 || type > k) continue;   // defensive bound check
            if (seen[type] == j) continue;         // duplicate type for this problem
            seen[type] = j;
            din.addEdge(type, k + j, 1);
        }
    }

    int flow = din.maxflow(S, T);

    if (total > n || flow < total) {
        printf("No Solution!\n");
        return 0;
    }

    for (int i = 1; i <= k; ++i) {
        printf("%d:", i);
        for (size_t e = 0; e < din.g[i].size(); ++e) {
            const Dinic::Edge &ed = din.g[i][e];
            if (ed.to >= k + 1 && ed.to <= k + n && ed.cap == 0) {
                printf(" %d", ed.to - k);
            }
        }
        printf("\n");
    }
    return 0;
}
