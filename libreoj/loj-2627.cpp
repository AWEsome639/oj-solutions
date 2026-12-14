#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to, rev;
    long long cap;
};

struct Dinic {
    int n;
    vector<vector<Edge>> g;
    vector<int> level, it;
    Dinic(int n) : n(n), g(n), level(n), it(n) {}
    void addEdge(int u, int v, long long cap) {
        g[u].push_back({v, (int)g[v].size(), cap});
        g[v].push_back({u, (int)g[u].size() - 1, 0});
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0; q.push(s);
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
    long long dfs(int u, int t, long long f) {
        if (u == t) return f;
        for (int &i = it[u]; i < (int)g[u].size(); ++i) {
            Edge &e = g[u][i];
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

int N, M, T;
struct Flight { int x, y, z; };
vector<Flight> fl;

bool check(int H) {
    int S = 0, nodes = N * (H + 1) + 1;
    Dinic din(nodes);
    din.addEdge(S, 1, T);
    for (int d = 1; d <= H; ++d) {
        for (int u = 1; u <= N; ++u) {
            int a = (d - 1) * N + u;
            int b = d * N + u;
            din.addEdge(a, b, T);
        }
        for (auto &f : fl) {
            int a = (d - 1) * N + f.x;
            int b = d * N + f.y;
            din.addEdge(a, b, f.z);
        }
    }
    int sink = H * N + N;
    return din.maxflow(S, sink) >= T;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> M >> T;
    fl.resize(M);
    for (auto &f : fl) cin >> f.x >> f.y >> f.z;

    int lo = 1, hi = 5000, ans = hi;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (check(mid)) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    cout << ans << '\n';
    return 0;
}
// Time: O(log H * Dinic), Memory: O((N+M)H)
