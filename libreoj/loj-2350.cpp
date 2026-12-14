#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll INF = (ll)4e18;

int n, m;
vector<vector<pair<int, ll>>> g;

vector<ll> dijkstra(int s) {
    vector<ll> d(n + 1, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    d[s] = 0; pq.push({0, s});
    while (!pq.empty()) {
        auto p = pq.top(); pq.pop();
        int u = p.second; ll du = p.first;
        if (du != d[u]) continue;
        for (auto &e : g[u]) {
            int v = e.first; ll w = e.second;
            if (d[v] > du + w) { d[v] = du + w; pq.push({d[v], v}); }
        }
    }
    return d;
}

int main() {
    int S, T, U, V;
    scanf("%d%d", &n, &m);
    scanf("%d%d", &S, &T);
    scanf("%d%d", &U, &V);
    g.assign(n + 1, {});
    for (int i = 0; i < m; i++) {
        int a, b; ll c;
        scanf("%d%d%lld", &a, &b, &c);
        g[a].push_back({b, c});
        g[b].push_back({a, c});
    }
    vector<ll> dS = dijkstra(S);
    vector<ll> dT = dijkstra(T);
    vector<ll> dU = dijkstra(U);
    vector<ll> dV = dijkstra(V);
    ll D = dS[T];

    vector<vector<int>> dag(n + 1);
    for (int u = 1; u <= n; u++) {
        for (auto &e : g[u]) {
            int v = e.first; ll w = e.second;
            if (dS[u] < INF && dT[v] < INF && dS[u] + w + dT[v] == D) {
                dag[u].push_back(v);
            }
        }
    }
    vector<int> ord(n);
    for (int i = 0; i < n; i++) ord[i] = i + 1;
    sort(ord.begin(), ord.end(), [&](int a, int b) { return dS[a] < dS[b]; });

    vector<ll> bestU = dU, bestV = dV;
    for (int u : ord) {
        for (int v : dag[u]) {
            bestU[v] = min(bestU[v], bestU[u]);
            bestV[v] = min(bestV[v], bestV[u]);
        }
    }
    ll ans = dU[V];
    for (int v = 1; v <= n; v++) {
        if (bestU[v] < INF && dV[v] < INF) ans = min(ans, bestU[v] + dV[v]);
        if (bestV[v] < INF && dU[v] < INF) ans = min(ans, bestV[v] + dU[v]);
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O((n+m) log n), Memory: O(n+m)
