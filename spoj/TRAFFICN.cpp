#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll INF = (1LL << 62);

static vector<ll> dijkstra(int n, int src, const vector<vector<pair<int, int> > >& g) {
    vector<ll> dist(n + 1, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int> >, greater<pair<ll, int> > > pq;
    dist[src] = 0;
    pq.push(make_pair(0LL, src));
    while (!pq.empty()) {
        pair<ll, int> top = pq.top();
        pq.pop();
        ll d = top.first;
        int u = top.second;
        if (d != dist[u]) continue;
        for (size_t i = 0; i < g[u].size(); i++) {
            int v = g[u][i].first;
            int w = g[u][i].second;
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push(make_pair(dist[v], v));
            }
        }
    }
    return dist;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int n, m, k, s, t;
        scanf("%d %d %d %d %d", &n, &m, &k, &s, &t);
        vector<vector<pair<int, int> > > adj(n + 1), radj(n + 1);
        for (int i = 0; i < m; i++) {
            int d, c, l;
            scanf("%d %d %d", &d, &c, &l);
            adj[d].push_back(make_pair(c, l));
            radj[c].push_back(make_pair(d, l));
        }
        vector<ll> ds = dijkstra(n, s, adj);
        vector<ll> dt = dijkstra(n, t, radj);
        ll ans = ds[t];
        for (int i = 0; i < k; i++) {
            int u, v, q;
            scanf("%d %d %d", &u, &v, &q);
            if (ds[u] < INF && dt[v] < INF) {
                ll cand = ds[u] + q + dt[v];
                if (cand < ans) ans = cand;
            }
            if (ds[v] < INF && dt[u] < INF) {
                ll cand = ds[v] + q + dt[u];
                if (cand < ans) ans = cand;
            }
        }
        if (ans >= INF / 2) out += "-1\n";
        else { out += to_string(ans); out.push_back('\n'); }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
