#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;

struct Dinic {
    struct Edge {
        int to, rev;
        long long cap;
    };
    vector<vector<Edge>> g;
    vector<int> level, iter;
    Dinic(int n) : g(n), level(n), iter(n) {}
    void addEdge(int from, int to, long long cap) {
        g[from].push_back({to, (int)g[to].size(), cap});
        g[to].push_back({from, (int)g[from].size() - 1, 0});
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
    long long dfs(int v, int t, long long f) {
        if (v == t) return f;
        for (int &i = iter[v]; i < (int)g[v].size(); i++) {
            Edge &e = g[v][i];
            if (e.cap > 0 && level[e.to] == level[v] + 1) {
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
    long long maxFlow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            fill(iter.begin(), iter.end(), 0);
            long long f;
            while ((f = dfs(s, t, INF)) > 0) flow += f;
        }
        return flow;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    int S = 0, moon = n + 1;
    int layerSize = n + 2;
    vector<long long> H(m);
    vector<vector<int>> route(m);
    for (int i = 0; i < m; i++) {
        int r;
        cin >> H[i] >> r;
        route[i].resize(r);
        for (int j = 0; j < r; j++) {
            int x;
            cin >> x;
            if (x == -1) x = moon;
            route[i][j] = x;
        }
    }

    int maxLayers = 300;
    int totalNodes = (maxLayers + 1) * layerSize + 2;
    Dinic dinic(totalNodes);
    int sink = totalNodes - 1;
    auto node = [&](int t, int id) { return t * layerSize + id; };

    dinic.addEdge(S, node(0, 0), k);

    long long flow = 0;
    int answer = -1;
    for (int t = 0; t < maxLayers; t++) {
        // wait edges from layer t to t+1
        for (int u = 0; u <= moon; u++) {
            dinic.addEdge(node(t, u), node(t + 1, u), INF);
        }
        // ship edges
        for (int i = 0; i < m; i++) {
            int r = route[i].size();
            int a = route[i][t % r];
            int b = route[i][(t + 1) % r];
            dinic.addEdge(node(t, a), node(t + 1, b), H[i]);
        }
        // moon at layer t+1 to sink
        dinic.addEdge(node(t + 1, moon), sink, INF);
        flow += dinic.maxFlow(S, sink);
        if (flow >= k) { answer = t + 1; break; }
    }
    if (answer < 0) cout << 0 << "\n";
    else cout << answer << "\n";
    return 0;
}
// Time: O(layers * maxflow), Memory: O(layers * n)
