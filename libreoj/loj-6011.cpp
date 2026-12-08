#include <bits/stdc++.h>
using namespace std;
struct Edge { int to; long long cap; int cost, rev; };
static vector<Edge> g[250];
static void addEdge(int u, int v, long long cap, int cost) {
    g[u].push_back({v, cap, cost, (int)g[v].size()});
    g[v].push_back({u, 0, -cost, (int)g[u].size() - 1});
}
static const long long INF = (long long)1e18;
// returns {flow, cost}
static pair<long long, long long> mcmf(int s, int t, int N) {
    long long flow = 0; long long cost = 0;
    while (true) {
        vector<long long> dist(N, INF);
        vector<int> inq(N, 0), pv(N, -1), pe(N, -1);
        deque<int> q;
        dist[s] = 0; q.push_back(s); inq[s] = 1;
        while (!q.empty()) {
            int v = q.front(); q.pop_front(); inq[v] = 0;
            for (int i = 0; i < (int)g[v].size(); i++) {
                Edge &e = g[v][i];
                if (e.cap > 0 && dist[e.to] > dist[v] + e.cost) {
                    dist[e.to] = dist[v] + e.cost;
                    pv[e.to] = v; pe[e.to] = i;
                    if (!inq[e.to]) { inq[e.to] = 1; q.push_back(e.to); }
                }
            }
        }
        if (dist[t] >= INF) break;
        long long f = (long long)4e18;
        for (int v = t; v != s; v = pv[v]) f = min(f, g[pv[v]][pe[v]].cap);
        for (int v = t; v != s; v = pv[v]) {
            Edge &e = g[pv[v]][pe[v]];
            e.cap -= f;
            g[v][e.rev].cap += f;
        }
        flow += f;
        cost += f * dist[t];
    }
    return {flow, cost};
}
int main() {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 0;
    vector<int> a(m + 1), b(n + 1);
    for (int i = 1; i <= m; i++) scanf("%d", &a[i]);
    for (int j = 1; j <= n; j++) scanf("%d", &b[j]);
    int S = 0, T = m + n + 1, N = m + n + 2;
    long long INF_CAP = (long long)1e18;
    vector<vector<int>> cost(m + 1, vector<int>(n + 1));
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++) scanf("%d", &cost[i][j]);
    // min cost
    for (int i = 1; i <= m; i++) addEdge(S, i, a[i], 0);
    for (int j = 1; j <= n; j++) addEdge(m + j, T, b[j], 0);
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            addEdge(i, m + j, INF_CAP, cost[i][j]);
    long long minCost = mcmf(S, T, N).second;
    // reset graph, negative costs for max
    for (int i = 0; i < N; i++) g[i].clear();
    for (int i = 1; i <= m; i++) addEdge(S, i, a[i], 0);
    for (int j = 1; j <= n; j++) addEdge(m + j, T, b[j], 0);
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            addEdge(i, m + j, INF_CAP, -cost[i][j]);
    long long maxCost = -mcmf(S, T, N).second;
    printf("%lld\n%lld\n", minCost, maxCost);
    return 0;
}
