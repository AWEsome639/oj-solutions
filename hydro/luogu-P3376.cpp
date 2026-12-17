#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Edge {
    int to;
    int rev;
    ll cap;
};

int n, m, s, t;
vector<vector<Edge> > g;
vector<int> level;
vector<int> iter_pos;

// Add a directed edge u -> v with capacity cap, plus its residual reverse edge.
void add_edge(int u, int v, ll cap) {
    Edge a;
    a.to = v;
    a.rev = (int)g[v].size();
    a.cap = cap;
    g[u].push_back(a);

    Edge b;
    b.to = u;
    b.rev = (int)g[u].size() - 1;
    b.cap = 0;
    g[v].push_back(b);
}

// Build level graph from source by BFS on edges with positive residual capacity.
bool bfs() {
    level.assign(n + 1, -1);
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

// Send flow along the level graph, current-arc optimization applied.
ll dfs(int v, ll f) {
    if (v == t) return f;
    for (int &i = iter_pos[v]; i < (int)g[v].size(); i++) {
        Edge &e = g[v][i];
        if (e.cap > 0 && level[e.to] == level[v] + 1) {
            ll d = dfs(e.to, f < e.cap ? f : e.cap);
            if (d > 0) {
                e.cap -= d;
                g[e.to][e.rev].cap += d;
                return d;
            }
        }
    }
    return 0;
}

ll max_flow() {
    ll flow = 0;
    while (bfs()) {
        iter_pos.assign(n + 1, 0);
        ll f;
        while ((f = dfs(s, (ll)1 << 62)) > 0) {
            flow += f;
        }
    }
    return flow;
}

int main() {
    if (scanf("%d %d %d %d", &n, &m, &s, &t) != 4) return 0;
    g.assign(n + 1, vector<Edge>());
    for (int i = 0; i < m; i++) {
        int u, v;
        ll w;
        scanf("%d %d %lld", &u, &v, &w);
        if (w > 0) add_edge(u, v, w);
    }
    printf("%lld\n", max_flow());
    return 0;
}
