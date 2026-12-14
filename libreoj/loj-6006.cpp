#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge {
        int to, cap, rev;
    };
    vector<vector<Edge>> g;
    vector<int> level, iter;
    int n;
    Dinic(int n): g(n), level(n), iter(n), n(n) {}
    void addEdge(int from, int to, int cap) {
        g[from].push_back({to, cap, (int)g[to].size()});
        g[to].push_back({from, 0, (int)g[from].size() - 1});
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
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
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
    int maxFlow(int s, int t) {
        int flow = 0;
        while (bfs(s, t)) {
            fill(iter.begin(), iter.end(), 0);
            int f;
            while ((f = dfs(s, t, INT_MAX)) > 0) flow += f;
        }
        return flow;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k, n;
    if (!(cin >> k >> n)) return 0;
    int S = 0, T = k + n + 1;
    Dinic dinic(T + 1);
    vector<int> need(k + 1);
    int m = 0;
    for (int i = 1; i <= k; ++i) {
        cin >> need[i];
        m += need[i];
        dinic.addEdge(S, i, need[i]);
    }
    for (int j = 1; j <= n; ++j) {
        int p; cin >> p;
        int qnode = k + j;
        dinic.addEdge(qnode, T, 1);
        for (int t = 0; t < p; ++t) {
            int type; cin >> type;
            dinic.addEdge(type, qnode, 1);
        }
    }
    int flow = dinic.maxFlow(S, T);
    if (flow < m) {
        cout << "No Solution!\n";
        return 0;
    }
    for (int i = 1; i <= k; ++i) {
        cout << i << ":";
        for (const auto &e : dinic.g[i]) {
            if (e.to > k && e.to <= k + n && e.cap == 0) {
                // flow on this forward edge: original cap 1, remaining cap 0
                cout << ' ' << e.to - k;
            }
        }
        cout << " \n";
    }
    return 0;
}
