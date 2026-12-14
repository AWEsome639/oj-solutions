#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to, rev;
    long long cap;
};

vector<vector<Edge>> g;

void addEdge(int u, int v, long long cap) {
    g[u].push_back({v, (int)g[v].size(), cap});
    g[v].push_back({u, (int)g[u].size() - 1, 0});
}

vector<int> level, iter;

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
    for (int &i = iter[v]; i < (int)g[v].size(); ++i) {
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    int a, b;
    cin >> a >> b;
    vector<long long> c(n + 1);
    for (int i = 1; i <= n; ++i) cin >> c[i];

    int V = 2 * n + 1;
    g.assign(V, vector<Edge>());
    level.assign(V, 0);
    iter.assign(V, 0);

    auto in = [&](int v) { return v; };
    auto out = [&](int v) { return n + v; };

    const long long INF = (long long)4e18;
    for (int v = 1; v <= n; ++v) {
        addEdge(in(v), out(v), c[v]);
    }
    for (int i = 0; i < m; ++i) {
        int x, y;
        cin >> x >> y;
        addEdge(out(x), in(y), INF);
        addEdge(out(y), in(x), INF);
    }

    int S = in(a), T = out(b);
    while (bfs(S, T)) {
        fill(iter.begin(), iter.end(), 0);
        while (dfs(S, T, INF) > 0) {}
    }

    vector<char> vis(V, 0);
    queue<int> q;
    vis[S] = 1;
    q.push(S);
    while (!q.empty()) {
        int v = q.front(); q.pop();
        for (const Edge &e : g[v]) {
            if (e.cap > 0 && !vis[e.to]) {
                vis[e.to] = 1;
                q.push(e.to);
            }
        }
    }

    vector<int> ans;
    for (int v = 1; v <= n; ++v) {
        if (v == a || v == b) continue;
        if (vis[in(v)] && !vis[out(v)]) ans.push_back(v);
    }
    sort(ans.begin(), ans.end());
    for (int i = 0; i < (int)ans.size(); ++i) {
        if (i) cout << " ";
        cout << ans[i];
    }
    cout << "\n";
    return 0;
}
// Time: O(V^2*E), Memory: O(V+E)
