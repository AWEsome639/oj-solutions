#include <bits/stdc++.h>
using namespace std;

struct Edge { int to, cap, rev; double cost; };
static vector<vector<Edge> > g;

static void addEdge(int u, int v, int cap, double cost) {
    Edge a; a.to = v; a.cap = cap; a.rev = (int)g[v].size(); a.cost = cost;
    Edge b; b.to = u; b.cap = 0; b.rev = (int)g[u].size(); b.cost = -cost;
    g[u].push_back(a);
    g[v].push_back(b);
}

int main() {
    int N, K;
    if (scanf("%d %d", &N, &K) != 2) return 0;
    vector<double> AS(N + 1);
    vector<int> AM(N + 1);
    for (int i = 1; i <= N; ++i) scanf("%lf", &AS[i]);
    for (int i = 1; i <= N; ++i) scanf("%d", &AM[i]);
    vector<int> german(N + 1);
    for (int i = 1; i <= N; ++i) scanf("%d", &german[i]);
    int S = 0, T = N + 1, V = N + 2;
    g.assign(V, vector<Edge>());
    for (int i = 1; i <= N; ++i) {
        if (AM[i] > 0 && AS[i] > 0.0) {
            addEdge(S, i, AM[i], -log(AS[i]));
        }
        if (german[i]) addEdge(i, T, K, 0.0);
    }
    int i, j, m;
    double s;
    while (scanf("%d %d", &i, &j) == 2) {
        if (i == -1 && j == -1) break;
        if (scanf("%lf %d", &s, &m) != 2) break;
        if (s > 0.0 && m > 0) {
            double c = -log(s);
            if (c < 0) c = 0;
            addEdge(i, j, m, c);
            addEdge(j, i, m, c);
        }
    }
    const double BIG = 1e100;
    vector<double> h(V, 0.0), dist(V);
    vector<int> prevv(V), preve(V);
    // initial potentials via SPFA (negative edges exist: S -> i)
    {
        vector<char> inq(V, 0);
        queue<int> q;
        for (int v = 0; v < V; ++v) { dist[v] = BIG; h[v] = 0; }
        dist[S] = 0.0; q.push(S); inq[S] = 1;
        while (!q.empty()) {
            int v = q.front(); q.pop(); inq[v] = 0;
            for (int e = 0; e < (int)g[v].size(); ++e) {
                const Edge &ed = g[v][e];
                if (ed.cap <= 0) continue;
                if (dist[v] + ed.cost < dist[ed.to] - 1e-12) {
                    dist[ed.to] = dist[v] + ed.cost;
                    if (!inq[ed.to]) { inq[ed.to] = 1; q.push(ed.to); }
                }
            }
        }
        for (int v = 0; v < V; ++v) if (dist[v] < BIG / 2) h[v] = dist[v];
    }
    int flow = 0;
    double totalCost = 0.0;
    int iters = 0;
    while (flow < K) {
        iters++;
        for (int v = 0; v < V; ++v) dist[v] = BIG;
        dist[S] = 0.0;
        priority_queue<pair<double,int>, vector<pair<double,int> >, greater<pair<double,int> > > pq;
        pq.push(make_pair(0.0, S));
        while (!pq.empty()) {
            pair<double,int> top = pq.top(); pq.pop();
            double d = top.first; int u = top.second;
            if (d > dist[u] + 1e-12) continue;
            for (int e = 0; e < (int)g[u].size(); ++e) {
                const Edge &ed = g[u][e];
                if (ed.cap <= 0) continue;
                double rc = ed.cost + h[u] - h[ed.to];
                if (rc < 0 && rc > -1e-9) rc = 0;
                double nd = d + rc;
                if (nd < dist[ed.to] - 1e-12) {
                    dist[ed.to] = nd; prevv[ed.to] = u; preve[ed.to] = e;
                    pq.push(make_pair(nd, ed.to));
                }
            }
        }
        if (dist[T] >= BIG / 2) break;
        for (int v = 0; v < V; ++v) if (dist[v] < BIG / 2) h[v] += dist[v];
        int add = K - flow;
        for (int v = T; v != S; v = prevv[v]) add = min(add, g[prevv[v]][preve[v]].cap);
        if (add <= 0) break;
        flow += add;
        totalCost += add * h[T];
        for (int v = T; v != S; v = prevv[v]) {
            Edge &ed = g[prevv[v]][preve[v]];
            ed.cap -= add;
            g[v][ed.rev].cap += add;
        }
    }
    (void)iters;
    double P = (flow < K) ? 0.0 : exp(-totalCost);
    if (P <= 0.0) { printf("0\n"); return 0; }
    int e = (int)floor(log10(P));
    int digits = 4 - e;
    if (digits < 0) digits = 0;
    if (digits > 30) digits = 30;
    printf("%.*f\n", digits, P);
    return 0;
}
