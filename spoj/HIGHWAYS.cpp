#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll INF = (ll)4e18;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n, m, s, t;
        scanf("%d %d %d %d", &n, &m, &s, &t);
        vector<vector<pair<int, int> > > adj(n + 1);
        for (int i = 0; i < m; i++) {
            int u, v, w;
            scanf("%d %d %d", &u, &v, &w);
            adj[u].push_back(make_pair(v, w));
            adj[v].push_back(make_pair(u, w));
        }
        vector<ll> dist(n + 1, INF);
        priority_queue<pair<ll, int>, vector<pair<ll, int> >, greater<pair<ll, int> > > pq;
        dist[s] = 0;
        pq.push(make_pair(0, s));
        while (!pq.empty()) {
            pair<ll, int> top = pq.top();
            pq.pop();
            ll d = top.first;
            int u = top.second;
            if (d != dist[u]) continue;
            if (u == t) break;
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].first;
                int w = adj[u][i].second;
                if (d + w < dist[v]) {
                    dist[v] = d + w;
                    pq.push(make_pair(dist[v], v));
                }
            }
        }
        if (dist[t] >= INF / 2) printf("NONE\n");
        else printf("%lld\n", dist[t]);
    }
    return 0;
}
