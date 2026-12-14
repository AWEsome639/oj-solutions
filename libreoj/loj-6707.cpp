#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Edge { int to, cap; ll cost; int rev; };
vector<vector<Edge>> g;
void addEdge(int u, int v, int cap, ll cost) {
    g[u].push_back({v, cap, cost, (int)g[v].size()});
    g[v].push_back({u, 0, -cost, (int)g[u].size()-1});
}
int N;
bool spfa(int s, int t, vector<int>& prevV, vector<int>& prevE, vector<ll>& dist) {
    dist.assign(N, LLONG_MAX);
    vector<bool> inq(N, false);
    queue<int> q;
    dist[s] = 0; q.push(s); inq[s] = true;
    while (!q.empty()) {
        int u = q.front(); q.pop(); inq[u] = false;
        for (int i = 0; i < (int)g[u].size(); i++) {
            Edge& e = g[u][i];
            if (e.cap > 0 && dist[e.to] > dist[u] + e.cost) {
                dist[e.to] = dist[u] + e.cost;
                prevV[e.to] = u; prevE[e.to] = i;
                if (!inq[e.to]) { q.push(e.to); inq[e.to] = true; }
            }
        }
    }
    return dist[t] != LLONG_MAX;
}
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    int S = n + m, T = n + m + 1;
    N = T + 1;
    g.assign(N, {});
    vector<vector<ll>> w(n, vector<ll>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) scanf("%lld", &w[i][j]);
    vector<ll> x(n), y(m);
    for (int i = 0; i < n; i++) scanf("%lld", &x[i]);
    for (int j = 0; j < m; j++) scanf("%lld", &y[j]);
    for (int i = 0; i < n; i++) addEdge(S, i, (int)x[i], 0);
    for (int j = 0; j < m; j++) addEdge(n + j, T, (int)y[j], 0);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            addEdge(i, n + j, 1, -w[i][j]);
    ll totalCost = 0;
    vector<int> prevV(N), prevE(N);
    vector<ll> dist;
    while (spfa(S, T, prevV, prevE, dist)) {
        if (dist[T] >= 0) break;
        int flow = INT_MAX;
        for (int v = T; v != S; v = prevV[v])
            flow = min(flow, g[prevV[v]][prevE[v]].cap);
        for (int v = T; v != S; v = prevV[v]) {
            Edge& e = g[prevV[v]][prevE[v]];
            e.cap -= flow;
            g[v][e.rev].cap += flow;
        }
        totalCost += dist[T] * flow;
    }
    printf("%lld\n", -totalCost);
    return 0;
}
// Time: O(F * V * E), Memory: O(V + E)
