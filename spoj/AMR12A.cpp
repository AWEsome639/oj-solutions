#include <bits/stdc++.h>
using namespace std;
struct Dinic {
    struct Edge { int to, rev, cap; };
    int n;
    vector<vector<Edge>> g;
    vector<int> level, it;
    Dinic(int n) : n(n), g(n), level(n), it(n) {}
    void addEdge(int s, int t, int cap) {
        Edge a{t, (int)g[t].size(), cap};
        Edge b{s, (int)g[s].size(), 0};
        g[s].push_back(a); g[t].push_back(b);
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q; level[s] = 0; q.push(s);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (const Edge& e : g[v]) if (e.cap > 0 && level[e.to] < 0) {
                level[e.to] = level[v] + 1; q.push(e.to);
            }
        }
        return level[t] >= 0;
    }
    int dfs(int v, int t, int f) {
        if (v == t) return f;
        for (int& i = it[v]; i < (int)g[v].size(); ++i) {
            Edge& e = g[v][i];
            if (e.cap > 0 && level[e.to] == level[v] + 1) {
                int got = dfs(e.to, t, min(f, e.cap));
                if (got > 0) { e.cap -= got; g[e.to][e.rev].cap += got; return got; }
            }
        }
        return 0;
    }
    int maxflow(int s, int t, int limit) {
        int flow = 0;
        while (flow < limit && bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (flow < limit) {
                int f = dfs(s, t, limit - flow);
                if (!f) break;
                flow += f;
            }
        }
        return flow;
    }
};
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N, M, K, C;
        scanf("%d %d %d %d", &N, &M, &K, &C);
        vector<vector<int>> t(N, vector<int>(M));
        int maxT = 0;
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < M; ++j) { scanf("%d", &t[i][j]); maxT = max(maxT, t[i][j]); }
        auto feasible = [&](int X) {
            // nodes: 0 source; 1..N hobbits; then per hole: R_j and H_j; sink last
            int S = 0;
            int baseH = 1 + N;
            int baseR = baseH + M;
            int sink = baseR + M;
            Dinic din(sink + 1);
            for (int i = 0; i < N; ++i) din.addEdge(S, 1 + i, 1);
            for (int j = 0; j < M; ++j) {
                int H = baseH + j, R = baseR + j;
                din.addEdge(H, sink, 2);
                din.addEdge(R, H, 1);
            }
            for (int i = 0; i < N; ++i)
                for (int j = 0; j < M; ++j) {
                    int tt = t[i][j];
                    if (tt <= X) {
                        if (tt <= X - C) din.addEdge(1 + i, baseH + j, 1);
                        else din.addEdge(1 + i, baseR + j, 1);
                    }
                }
            return din.maxflow(S, sink, K) >= K;
        };
        int lo = 0, hi = maxT + C;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (feasible(mid)) hi = mid; else lo = mid + 1;
        }
        printf("%d\n", lo);
    }
    return 0;
}
