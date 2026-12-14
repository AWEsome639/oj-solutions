#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
struct Edge { int to, cap, cost, rev; };
vector<vector<Edge>> g;
void addEdge(int u, int v, int cap, int cost) {
    g[u].push_back({v, cap, cost, (int)g[v].size()});
    g[v].push_back({u, 0, -cost, (int)g[u].size() - 1});
}

int n, m;
int dist[405], prevv[405], preve[405];
bool inq[405];

bool spfa(int s, int t) {
    fill(dist, dist + 405, INF);
    fill(inq, inq + 405, false);
    dist[s] = 0;
    queue<int> q; q.push(s); inq[s] = true;
    while (!q.empty()) {
        int u = q.front(); q.pop(); inq[u] = false;
        for (size_t i = 0; i < g[u].size(); i++) {
            Edge &e = g[u][i];
            if (e.cap > 0 && dist[e.to] > dist[u] + e.cost) {
                dist[e.to] = dist[u] + e.cost;
                prevv[e.to] = u; preve[e.to] = i;
                if (!inq[e.to]) { q.push(e.to); inq[e.to] = true; }
            }
        }
    }
    return dist[t] != INF;
}

int main() {
    scanf("%d%d", &n, &m);
    int S = 1, T = n;
    g.assign(2 * n + 2, {});
    for (int v = 1; v <= n; v++) {
        int cap = (v == S || v == T) ? INF : 1;
        addEdge(v, v + n, cap, 0);
    }
    for (int i = 0; i < m; i++) {
        int a, b, c; scanf("%d%d%d", &a, &b, &c);
        addEdge(a + n, b, 1, c);
    }
    int flow = 0, cost = 0;
    while (spfa(S, T)) {
        int f = INF;
        for (int v = T; v != S; v = prevv[v]) f = min(f, g[prevv[v]][preve[v]].cap);
        flow += f;
        cost += f * dist[T];
        for (int v = T; v != S; v = prevv[v]) {
            Edge &e = g[prevv[v]][preve[v]];
            e.cap -= f;
            g[v][e.rev].cap += f;
        }
    }
    printf("%d %d\n", flow, cost);
    return 0;
}
// Time: O(flow * (V+E)), Memory: O(V+E)
