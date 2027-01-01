#include <bits/stdc++.h>
using namespace std;

// GASOLINE - neither the store nor the delivery location is known, so the bike
// must be able to cover every possible store->delivery pair: the answer is the
// diameter of the (undirected, weighted) road graph, i.e. the largest shortest
// path distance over all pairs.  Disconnected graph -> -1.

typedef long long ll;
static const ll INF = (ll)4e18;

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<vector<pair<int, int>>> adj(n);
        for (int i = 0; i < m; i++) {
            int a, b, l;
            scanf("%d %d %d", &a, &b, &l);
            adj[a].push_back(make_pair(b, l));
            adj[b].push_back(make_pair(a, l));
        }
        ll diam = 0;
        bool ok = true;
        vector<ll> dist(n);
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
        for (int s = 0; s < n && ok; s++) {
            fill(dist.begin(), dist.end(), INF);
            dist[s] = 0;
            pq.push(make_pair(0LL, s));
            while (!pq.empty()) {
                pair<ll, int> top = pq.top();
                pq.pop();
                ll d = top.first;
                int u = top.second;
                if (d > dist[u]) continue;
                for (size_t k = 0; k < adj[u].size(); k++) {
                    int v = adj[u][k].first;
                    ll w = adj[u][k].second;
                    if (d + w < dist[v]) {
                        dist[v] = d + w;
                        pq.push(make_pair(dist[v], v));
                    }
                }
            }
            for (int v = 0; v < n; v++) {
                if (dist[v] >= INF) { ok = false; break; }
                if (dist[v] > diam) diam = dist[v];
            }
        }
        if (!ok) printf("-1\n");
        else printf("%lld\n", diam);
    }
    return 0;
}
