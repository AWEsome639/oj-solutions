#include <bits/stdc++.h>
using namespace std;
static long long gcdll(long long a, long long b) {
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}
struct Dinic {
    struct Edge { int to, rev, cap; };
    int n;
    vector<vector<Edge>> g;
    vector<int> level, it;
    Dinic(int n) : n(n), g(n), level(n), it(n) {}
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
            for (const auto &e : g[v]) {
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
        for (int &i = it[v]; i < (int)g[v].size(); ++i) {
            Edge &e = g[v][i];
            if (e.cap > 0 && level[e.to] == level[v] + 1) {
                int ret = dfs(e.to, t, min(f, e.cap));
                if (ret > 0) {
                    e.cap -= ret;
                    g[e.to][e.rev].cap += ret;
                    return ret;
                }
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
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<long long> A(N), B(N);
    for (int i = 0; i < N; ++i) scanf("%lld", &A[i]);
    for (int j = 0; j < N; ++j) scanf("%lld", &B[j]);
    int S = 2 * N, T = 2 * N + 1;
    Dinic din(2 * N + 2);
    vector<int> w(N, 0), d(N, 0);
    long long lessCount = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (A[i] == B[j]) continue;
            if (gcdll(A[i], B[j]) <= 1) continue;
            din.addEdge(i, N + j, 1);
            if (A[i] < B[j]) {
                ++d[j];
                ++lessCount;
            } else {
                ++w[i];
            }
        }
    }
    long long sumW = 0;
    for (int i = 0; i < N; ++i) {
        if (w[i] > 0) din.addEdge(S, i, w[i]);
        if (d[i] > 0) din.addEdge(N + i, T, d[i]);
        sumW += w[i];
    }
    int flow = din.maxflow(S, T);
    long long ans = lessCount + sumW - flow;
    printf("%lld\n", ans);
    return 0;
}
