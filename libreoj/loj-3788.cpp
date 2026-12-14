#include <bits/stdc++.h>
using namespace std;

const double INF = 1e18;
const double EPS = 1e-9;

struct Edge { int to; long long t, s; };

int n, m;
vector<Edge> g[705];
vector<int> topo;
int indeg[705];

struct Dinic {
    struct E { int to, rev; double cap; };
    vector<vector<E>> g;
    vector<int> level, it;
    Dinic(int N) : g(N), level(N), it(N) {}
    void add(int u, int v, double c) {
        E a{v, (int)g[v].size(), c};
        E b{u, (int)g[u].size(), 0.0};
        g[u].push_back(a);
        g[v].push_back(b);
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q; level[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (const E &e : g[u]) {
                if (e.cap > EPS && level[e.to] < 0) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }
    double dfs(int u, int t, double f) {
        if (u == t) return f;
        for (int &i = it[u]; i < (int)g[u].size(); ++i) {
            E &e = g[u][i];
            if (e.cap > EPS && level[e.to] == level[u] + 1) {
                double d = dfs(e.to, t, min(f, e.cap));
                if (d > EPS) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }
    double maxflow(int s, int t) {
        double flow = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            double f;
            while ((f = dfs(s, t, INF)) > EPS) flow += f;
        }
        return flow;
    }
};

int main() {
    scanf("%d %d", &n, &m);
    vector<tuple<int,int,long long,long long>> raw;
    for (int i = 0; i < m; ++i) {
        int a, b; long long t, s;
        scanf("%d %d %lld %lld", &a, &b, &t, &s);
        g[a].push_back({b, t, s});
        indeg[b]++;
        raw.push_back({a, b, t, s});
    }
    int m1, n1;
    scanf("%d %d", &m1, &n1);

    // topological order of the DAG
    queue<int> q;
    for (int i = 1; i <= n; ++i) if (indeg[i] == 0) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        topo.push_back(u);
        for (const Edge &e : g[u]) {
            if (--indeg[e.to] == 0) q.push(e.to);
        }
    }

    // binary search the minimum ratio path for each entrance
    double lo = 0, hi = 20;
    vector<double> ratio(n1 + 1, INF);
    for (int it = 0; it < 60; ++it) {
        double mid = (lo + hi) / 2;
        vector<double> dist(n + 1, INF);
        dist[n] = 0;
        for (int u : topo) {
            if (dist[u] >= INF) continue;
            for (const Edge &e : g[u]) {
                double w = e.t - mid * e.s;
                if (dist[u] + w < dist[e.to]) dist[e.to] = dist[u] + w;
            }
        }
        bool ok = false;
        for (int i = 1; i <= n1; ++i) if (dist[i] < -EPS) ok = true;
        if (ok) hi = mid; else lo = mid;
    }
    double lambda = (lo + hi) / 2;
    {
        vector<double> dist(n + 1, INF);
        dist[n] = 0;
        for (int u : topo) {
            if (dist[u] >= INF) continue;
            for (const Edge &e : g[u]) {
                double w = e.t - lambda * e.s;
                if (dist[u] + w < dist[e.to]) dist[e.to] = dist[u] + w;
            }
        }
        for (int i = 1; i <= n1; ++i) {
            if (dist[i] < INF) ratio[i] = lambda;
        }
    }
    // refine per-node ratio: recompute ratio via Dinkelbach-like per node
    for (int i = 1; i <= n1; ++i) {
        if (ratio[i] >= INF) continue;
        double a = 0, b = 0;
        // recover actual path sum using shortest parent at lambda
        vector<double> dist(n + 1, INF);
        vector<int> par(n + 1, 0);
        dist[n] = 0;
        for (int u : topo) {
            if (dist[u] >= INF) continue;
            for (const Edge &e : g[u]) {
                double w = e.t - lambda * e.s;
                if (dist[u] + w < dist[e.to]) { dist[e.to] = dist[u] + w; par[e.to] = u; }
            }
        }
        // walk path
        int x = i; long long st = 0, ss = 0;
        while (x != n && x != 0) {
            int p = par[x];
            if (p == 0) break;
            for (const Edge &e : g[p]) if (e.to == x) { st += e.t; ss += e.s; break; }
            x = p;
        }
        if (ss > 0) ratio[i] = (double)st / ss;
    }

    // bipartite min-weight vertex cover: odd = left, even = right
    int S = 0, T = n1 + 1;
    Dinic din(T + 1);
    for (int i = 1; i <= n1; ++i) {
        if (i & 1) din.add(S, i, ratio[i]);
        else din.add(i, T, ratio[i]);
    }
    bool impossible = false;
    for (int i = 0; i < m1; ++i) {
        int u, v; scanf("%d %d", &u, &v);
        if (u % 2 == 0) swap(u, v);
        din.add(u, v, INF);
    }
    double flow = din.maxflow(S, T);
    if (flow >= INF / 2) { printf("-1\n"); return 0; }
    printf("%.1f\n", flow);
    return 0;
}
// Time: O(60*(n+m) + Dinic), Memory: O(n+m)
