#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge { int to, rev, cap; };
    int n;
    vector<vector<Edge>> g;
    vector<int> level, it;
    Dinic(int n) : n(n), g(n + 1), level(n + 1), it(n + 1) {}
    void addEdge(int s, int t, int cap) {
        Edge a{t, (int)g[t].size(), cap};
        Edge b{s, (int)g[s].size(), 0};
        g[s].push_back(a);
        g[t].push_back(b);
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0; q.push(s);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (size_t i = 0; i < g[v].size(); i++) {
                Edge &e = g[v][i];
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }
    int dfs(int v, int t, int f) {
        if (v == t) return f;
        for (int &i = it[v]; i < (int)g[v].size(); i++) {
            Edge &e = g[v][i];
            if (e.cap > 0 && level[v] < level[e.to]) {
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
    int maxflow(int s, int t) {
        int flow = 0;
        const int INF = 1000000000;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            int f;
            while ((f = dfs(s, t, INF)) > 0) flow += f;
        }
        return flow;
    }
};

int main() {
    int tc;
    if (scanf("%d", &tc) != 1) return 0;
    while (tc--) {
        int n;
        scanf("%d", &n);
        Dinic din(n);
        const int INF = 1000000000;
        for (int i = 1; i <= n - 1; i++) {
            int m;
            scanf("%d", &m);
            for (int k = 0; k < m; k++) {
                int j;
                scanf("%d", &j);
                int cap = (i == 1 || j == n) ? 1 : INF;
                din.addEdge(i, j, cap);
            }
        }
        printf("%d\n", din.maxflow(1, n));
    }
    return 0;
}
