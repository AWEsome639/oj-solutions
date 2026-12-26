#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll INF = 0x3f3f3f3f3f3f3f3fLL;

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    int totalNodes = n + k + 1;
    vector<vector<pair<int, ll>>> adj(totalNodes);
    for (int i = 1; i <= k; i++) {
        int m;
        scanf("%d", &m);
        int v = n + i;
        for (int j = 0; j < m; j++) {
            int t;
            ll w;
            scanf("%d %lld", &t, &w);
            adj[t].push_back({v, w});
            adj[v].push_back({t, w});
        }
    }
    vector<ll> dist(totalNodes, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    dist[1] = 0;
    pq.push({0, 1});
    while (!pq.empty()) {
        pair<ll, int> top = pq.top();
        pq.pop();
        ll d = top.first;
        int u = top.second;
        if (d != dist[u]) continue;
        for (size_t ei = 0; ei < adj[u].size(); ei++) {
            int to = adj[u][ei].first;
            ll w = adj[u][ei].second;
            ll nd = d + w;
            if (nd < dist[to]) {
                dist[to] = nd;
                pq.push({nd, to});
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        if (i > 1) printf(" ");
        if (dist[i] >= INF / 2) printf("%lld", INF);
        else printf("%lld", dist[i]);
    }
    printf("\n");
    return 0;
}
