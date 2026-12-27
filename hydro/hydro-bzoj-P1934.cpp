#include <bits/stdc++.h>
using namespace std;

// Simple Dinic max-flow implementation (no GCC builtins, no boost).
struct Dinic {
    struct Edge {
        int to;
        int cap;
        int rev;
    };
    int n;
    vector<vector<Edge> > g;
    vector<int> level;
    vector<int> iter;

    Dinic(int n_) : n(n_), g(n_), level(n_), iter(n_) {}

    void add_edge(int from, int to, int cap) {
        Edge a;
        a.to = to;
        a.cap = cap;
        a.rev = (int)g[to].size();
        Edge b;
        b.to = from;
        b.cap = 0;
        b.rev = (int)g[from].size();
        g[from].push_back(a);
        g[to].push_back(b);
    }

    bool bfs(int s, int t) {
        for (int i = 0; i < n; i++) level[i] = -1;
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (size_t i = 0; i < g[v].size(); i++) {
                const Edge &e = g[v][i];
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
        for (int &i = iter[v]; i < (int)g[v].size(); i++) {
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

    long long max_flow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            for (int i = 0; i < n; i++) iter[i] = 0;
            int f;
            while ((f = dfs(s, t, INT_MAX)) > 0) flow += f;
        }
        return flow;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<int> a(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> a[i];

    // nodes: 0 = source, 1..n = children, n+1 = sink
    Dinic din(n + 2);
    int s = 0;
    int t = n + 1;

    for (int i = 1; i <= n; i++) {
        if (a[i] == 1) {
            // if this child ends up on the sink side, he votes against
            // his own wish -> pay 1
            din.add_edge(s, i, 1);
        } else {
            din.add_edge(i, t, 1);
        }
    }

    for (int k = 0; k < m; k++) {
        int i, j;
        cin >> i >> j;
        if (i == j) continue;
        // friends voting differently costs 1
        din.add_edge(i, j, 1);
        din.add_edge(j, i, 1);
    }

    cout << din.max_flow(s, t) << "\n";
    return 0;
}
