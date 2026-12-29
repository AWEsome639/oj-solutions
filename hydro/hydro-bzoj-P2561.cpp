#include <bits/stdc++.h>
using namespace std;
struct Dinic {
    struct Edge { int to, rev, cap; };
    int n;
    vector<vector<Edge>> g;
    vector<int> level, it;
    Dinic(int n) : n(n), g(n), level(n), it(n) {}
    void addEdge(int u, int v, int cap) {
        Edge a{v, (int)g[v].size(), cap};
        Edge b{u, (int)g[u].size(), 0};
        g[u].push_back(a);
        g[v].push_back(b);
    }
    void addUndirected(int u, int v, int cap) {
        addEdge(u, v, cap);
        addEdge(v, u, cap);
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q; q.push(s); level[s] = 0;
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
        for (int &i = it[u]; i < (int)g[u].size(); i++) {
            Edge &e = g[u][i];
            if (e.cap > 0 && level[e.to] == level[u] + 1) {
                int got = dfs(e.to, t, min(f, e.cap));
                if (got > 0) { e.cap -= got; g[e.to][e.rev].cap += got; return got; }
            }
        }
        return 0;
    }
    int maxflow(int s, int t) {
        int flow = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (int f = dfs(s, t, 1000000000)) flow += f;
        }
        return flow;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    struct E { int u, v, w; };
    vector<E> edges(M);
    for (int i = 0; i < M; i++) cin >> edges[i].u >> edges[i].v >> edges[i].w;
    int u0, v0, L;
    cin >> u0 >> v0 >> L;
    int ans = 0;
    for (int side = 0; side < 2; side++) {
        Dinic din(N + 1);
        for (auto &e : edges) {
            if (side == 0 && e.w < L) din.addUndirected(e.u, e.v, 1);
            if (side == 1 && e.w > L) din.addUndirected(e.u, e.v, 1);
        }
        ans += din.maxflow(u0, v0);
    }
    cout << ans << "\n";
    return 0;
}
