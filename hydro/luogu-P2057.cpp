#include <bits/stdc++.h>
using namespace std;

// Min-cut model:
// source -> child with wish 1  (capacity 1: cost of voting against own wish)
// child with wish 0 -> sink   (capacity 1: cost of voting against own wish)
// friendship i-j: edge i->j and j->i, capacity 1 each
// (cost of one disagreeing pair). Answer = max flow / min cut.

struct Dinic {
    struct Edge {
        int to;
        int rev;
        int cap;
    };
    int n;
    vector<vector<Edge> > g;
    vector<int> level;
    vector<int> iter;

    explicit Dinic(int n_) : n(n_), g(n_), level(n_), iter(n_) {}

    void add_edge(int from, int to, int cap) {
        g[from].push_back(Edge{to, (int)g[to].size(), cap});
        g[to].push_back(Edge{from, (int)g[from].size() - 1, 0});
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
                const Edge &e = g[v][k];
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

    int max_flow(int s, int t) {
        const int INF = 1000000000;
        int flow = 0;
        while (true) {
            bfs(s);
            if (level[t] < 0) return flow;
            fill(iter.begin(), iter.end(), 0);
            int f;
            while ((f = dfs(s, t, INF)) > 0) flow += f;
        }
    }
};

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    int S = 0;
    int T = n + 1;
    Dinic din(T + 1);

    for (int i = 1; i <= n; ++i) {
        int x;
        scanf("%d", &x);
        if (x == 1) {
            din.add_edge(S, i, 1);
        } else {
            din.add_edge(i, T, 1);
        }
    }

    for (int k = 0; k < m; ++k) {
        int u, v;
        scanf("%d %d", &u, &v);
        din.add_edge(u, v, 1);
        din.add_edge(v, u, 1);
    }

    printf("%d\n", din.max_flow(S, T));
    return 0;
}
