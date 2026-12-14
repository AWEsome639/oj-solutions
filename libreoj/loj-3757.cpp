#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    long long cap;
    int rev;
};

vector<vector<Edge>> g;
vector<int> level, iter;

void addEdge(int u, int v, long long cap) {
    g[u].push_back({v, cap, (int)g[v].size()});
    g[v].push_back({u, 0, (int)g[u].size() - 1});
}

bool bfs(int s, int t) {
    fill(level.begin(), level.end(), -1);
    queue<int> q;
    level[s] = 0;
    q.push(s);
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
    for (int &i = iter[u]; i < (int)g[u].size(); i++) {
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    int sz = n + 1;
    int V = sz * sz;
    g.assign(V, {});
    level.resize(V);
    iter.resize(V);
    auto id = [&](int r, int c) { return r * sz + c; };

    // west to east
    for (int r = 0; r <= n; r++) {
        for (int c = 0; c < n; c++) {
            long long w; cin >> w;
            addEdge(id(r, c), id(r, c + 1), w);
        }
    }
    // north to south
    for (int r = 0; r < n; r++) {
        for (int c = 0; c <= n; c++) {
            long long w; cin >> w;
            addEdge(id(r, c), id(r + 1, c), w);
        }
    }
    // east to west
    for (int r = 0; r <= n; r++) {
        for (int c = 0; c < n; c++) {
            long long w; cin >> w;
            addEdge(id(r, c + 1), id(r, c), w);
        }
    }
    // south to north
    for (int r = 0; r < n; r++) {
        for (int c = 0; c <= n; c++) {
            long long w; cin >> w;
            addEdge(id(r + 1, c), id(r, c), w);
        }
    }

    int s = id(0, 0), t = id(n, n);
    long long flow = 0;
    while (bfs(s, t)) {
        fill(iter.begin(), iter.end(), 0);
        long long f;
        while ((f = dfs(s, t, LLONG_MAX)) > 0) flow += f;
    }
    cout << (long long)llround((double)flow) << "\n";
    return 0;
}
// Time: O(V^2 E), Memory: O(V+E)
