#include <bits/stdc++.h>
using namespace std;

// Dinic max flow
struct Dinic {
    struct Edge { int to, cap, rev; };
    vector<vector<Edge> > g;
    vector<int> level, iter;
    Dinic(int n) : g(n), level(n), iter(n) {}
    void addEdge(int from, int to, int cap) {
        g[from].push_back(Edge{to, cap, (int)g[to].size()});
        g[to].push_back(Edge{from, 0, (int)g[from].size() - 1});
    }
    void bfs(int s) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (size_t k = 0; k < g[v].size(); ++k) {
                Edge &e = g[v][k];
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
            }
        }
    }
    int dfs(int v, int t, int f) {
        if (v == t) return f;
        for (int &i = iter[v]; i < (int)g[v].size(); ++i) {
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
        while (true) {
            bfs(s);
            if (level[t] < 0) return flow;
            fill(iter.begin(), iter.end(), 0);
            int f;
            while ((f = dfs(s, t, INT_MAX)) > 0) flow += f;
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;
    vector<int> x(n + 1);
    for (int i = 1; i <= n; ++i) cin >> x[i];

    // f[i] = length of longest non-decreasing subsequence ending at i
    vector<int> f(n + 1, 1);
    int s = 0;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j < i; ++j)
            if (x[j] <= x[i] && f[j] + 1 > f[i]) f[i] = f[j] + 1;
        if (f[i] > s) s = f[i];
    }

    cout << s << "\n";

    // When s == 1 every single element is a valid subsequence.
    if (s == 1) {
        cout << n << "\n" << n << "\n";
        return 0;
    }

    int S = 0, T = 2 * n + 1;

    // Node i is split into i (in) and n+i (out); the edge in->out with
    // capacity 1 enforces "each element used at most once".
    // bigCap > 0 means x[1] and x[n] may be reused.
    auto solve = [&](int bigCap) -> int {
        Dinic din(2 * n + 2);
        for (int i = 1; i <= n; ++i) {
            int cap = 1;
            if (bigCap > 0 && (i == 1 || i == n)) cap = bigCap;
            din.addEdge(i, n + i, cap);
        }
        for (int i = 1; i <= n; ++i) {
            if (f[i] == 1) {
                int cap = 1;
                if (bigCap > 0 && i == 1) cap = bigCap;
                din.addEdge(S, i, cap);
            }
            if (f[i] == s) {
                int cap = 1;
                if (bigCap > 0 && i == n) cap = bigCap;
                din.addEdge(n + i, T, cap);
            }
            for (int j = i + 1; j <= n; ++j)
                if (x[i] <= x[j] && f[j] == f[i] + 1)
                    din.addEdge(n + i, j, 1);
        }
        return din.maxflow(S, T);
    };

    int ans2 = solve(0);
    int ans3 = solve(n + 1);

    cout << ans2 << "\n" << ans3 << "\n";
    return 0;
}
