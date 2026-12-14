#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge { int to, cap, rev; };
    vector<vector<Edge>> g;
    vector<int> level, it;
    int n;
    Dinic(int n) : n(n), g(n), level(n), it(n) {}
    void add_edge(int from, int to, int cap) {
        Edge a{to, cap, (int)g[to].size()};
        Edge b{from, 0, (int)g[from].size()};
        g[from].push_back(a);
        g[to].push_back(b);
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (const Edge &e : g[v]) {
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[v] + 1;
                    if (e.to == t) return true;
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
            if (e.cap > 0 && level[e.to] == level[v] + 1) {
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
            while (true) {
                int f = dfs(s, t, INT_MAX);
                if (!f) break;
                flow += f;
            }
        }
        return flow;
    }
};

int main() {
    int n1, n2, n3, m1, m2;
    if (scanf("%d %d %d %d %d", &n1, &n2, &n3, &m1, &m2) != 5) return 0;
    int S = 0;
    int X0 = 1;
    int Yin0 = X0 + n1;
    int Yout0 = Yin0 + n2;
    int Z0 = Yout0 + n2;
    int T = Z0 + n3;
    Dinic din(T + 1);
    for (int i = 0; i < n1; i++) din.add_edge(S, X0 + i, 1);
    for (int i = 0; i < n2; i++) din.add_edge(Yin0 + i, Yout0 + i, 1);
    for (int i = 0; i < n3; i++) din.add_edge(Z0 + i, T, 1);
    for (int i = 0; i < m1; i++) {
        int a, b; scanf("%d %d", &a, &b);
        din.add_edge(X0 + a - 1, Yin0 + b - 1, 1);
    }
    for (int i = 0; i < m2; i++) {
        int a, b; scanf("%d %d", &a, &b);
        din.add_edge(Yout0 + a - 1, Z0 + b - 1, 1);
    }
    printf("%d\n", din.max_flow(S, T));
    return 0;
}
