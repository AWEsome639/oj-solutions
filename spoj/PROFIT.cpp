#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge {
        int to, rev;
        long long cap;
    };
    vector<vector<Edge>> g;
    vector<int> level, iter;
    Dinic(int n) : g(n), level(n), iter(n) {}
    void add_edge(int from, int to, long long cap) {
        g[from].push_back({to, (int)g[to].size(), cap});
        g[to].push_back({from, (int)g[from].size() - 1, 0});
    }
    void bfs(int s) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (auto &e : g[v]) {
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
            }
        }
    }
    long long dfs(int v, int t, long long f) {
        if (v == t) return f;
        for (int &i = iter[v]; i < (int)g[v].size(); i++) {
            Edge &e = g[v][i];
            if (e.cap > 0 && level[v] < level[e.to]) {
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
    long long max_flow(int s, int t) {
        long long flow = 0;
        const long long INF = 1e18;
        while (true) {
            bfs(s);
            if (level[t] < 0) break;
            fill(iter.begin(), iter.end(), 0);
            long long f;
            while ((f = dfs(s, t, INF)) > 0) {
                flow += f;
            }
        }
        return flow;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<int> P(n + 1);
        for (int i = 1; i <= n; i++) cin >> P[i];
        int S = 0;
        int Tnode = n + m + 1;
        Dinic dinic(Tnode + 1);
        long long sumC = 0;
        for (int j = 1; j <= m; j++) {
            int a, b, c;
            cin >> a >> b >> c;
            sumC += c;
            int gnode = n + j;
            dinic.add_edge(S, gnode, c);
            dinic.add_edge(gnode, a, 1000000000LL);
            dinic.add_edge(gnode, b, 1000000000LL);
        }
        for (int i = 1; i <= n; i++) {
            dinic.add_edge(i, Tnode, P[i]);
        }
        long long flow = dinic.max_flow(S, Tnode);
        cout << sumC - flow << "\n";
    }
    return 0;
}
