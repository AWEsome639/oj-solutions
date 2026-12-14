#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge { int to, cap, rev; };
    vector<vector<Edge>> g;
    vector<int> level, it;
    int n;
    Dinic(int n) : n(n), g(n), level(n), it(n) {}
    void add_edge(int from, int to, int cap) {
        g[from].push_back({to, cap, (int)g[to].size()});
        g[to].push_back({from, 0, (int)g[from].size() - 1});
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0; q.push(s);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (const Edge &e : g[v]) {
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
    int max_flow(int s, int t) {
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
    int n1, n2, n3, m1, m2;
    scanf("%d %d %d %d %d", &n1, &n2, &n3, &m1, &m2);
    int S = 0;
    int X0 = 1, Y0 = X0 + n1, Z0 = Y0 + n2, T = Z0 + n3;
    Dinic dinic(T + 1);
    for (int i = 1; i <= n1; i++) dinic.add_edge(S, X0 + i - 1, 1);
    for (int i = 1; i <= n3; i++) dinic.add_edge(Z0 + i - 1, T, 1);
    for (int i = 0; i < m1; i++) {
        int a, b; scanf("%d %d", &a, &b);
        dinic.add_edge(X0 + a - 1, Y0 + b - 1, 1);
    }
    for (int i = 0; i < m2; i++) {
        int a, b; scanf("%d %d", &a, &b);
        dinic.add_edge(Y0 + a - 1, Z0 + b - 1, 1);
    }
    printf("%d\n", dinic.max_flow(S, T));
    return 0;
}
// Time: O(E sqrt V) for unit network, Memory: O(V+E)
