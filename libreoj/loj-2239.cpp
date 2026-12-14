#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct E { int to, rev; long long cap; };
    vector<vector<E>> g;
    vector<int> level, it;
    Dinic(int n) : g(n), level(n), it(n) {}
    void addEdge(int u, int v, long long c) {
        g[u].push_back({v, (int)g[v].size(), c});
        g[v].push_back({u, (int)g[u].size() - 1, 0});
    }
    void addUndir(int u, int v, long long c) {
        g[u].push_back({v, (int)g[v].size(), c});
        g[v].push_back({u, (int)g[u].size() - 1, c});
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q; level[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto &e : g[u])
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[u] + 1; q.push(e.to);
                }
        }
        return level[t] >= 0;
    }
    long long dfs(int u, int t, long long f) {
        if (u == t) return f;
        for (int &i = it[u]; i < (int)g[u].size(); i++) {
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
            fill(it.begin(), it.end(), 0);
            long long f;
            while ((f = dfs(s, t, LLONG_MAX)) > 0) flow += f;
        }
        return flow;
    }
};

bool check(int N, int a1, int a2, long long an, int b1, int b2, long long bn,
           const vector<string>& mat) {
    int S = N, T = N + 1;
    Dinic din(N + 2);
    din.addEdge(S, a1, 2 * an);
    din.addEdge(S, b1, 2 * bn);
    din.addEdge(a2, T, 2 * an);
    din.addEdge(b2, T, 2 * bn);
    const long long INF = 1LL << 60;
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++) {
            char c = mat[i][j];
            if (c == 'O') din.addUndir(i, j, 2);
            else if (c == 'N') din.addUndir(i, j, INF);
        }
    return din.maxflow(S, T) == 2 * (an + bn);
}

int main() {
    int N, a1, a2, b1, b2;
    long long an, bn;
    while (cin >> N >> a1 >> a2 >> an >> b1 >> b2 >> bn) {
        vector<string> mat(N);
        for (int i = 0; i < N; i++) cin >> mat[i];
        bool ok = check(N, a1, a2, an, b1, b2, bn, mat) &&
                  check(N, a1, a2, an, b2, b1, bn, mat);
        cout << (ok ? "Yes" : "No") << "\n";
    }
    return 0;
}
// Time: O(maxflow), Memory: O(N^2)
