#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static const ll INF = (ll)4e18;

struct Edge {
    int to;
    ll w;
};

// Dijkstra from src on the given adjacency list
static vector<ll> dijkstra(int n, const vector<vector<Edge> > &g, int src) {
    vector<ll> dist(n + 1, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int> >, greater<pair<ll, int> > > pq;
    dist[src] = 0;
    pq.push(make_pair((ll)0, src));
    while (!pq.empty()) {
        pair<ll, int> top = pq.top();
        pq.pop();
        ll d = top.first;
        int u = top.second;
        if (d > dist[u]) continue;
        if (d > INF) continue;
        size_t sz = g[u].size();
        for (size_t i = 0; i < sz; ++i) {
            int v = g[u][i].to;
            ll nd = d + g[u][i].w;
            if (nd < dist[v]) {
                dist[v] = nd;
                pq.push(make_pair(nd, v));
            }
        }
    }
    return dist;
}

int main() {
    int n, m, x;
    if (!(cin >> n >> m >> x)) return 0;

    vector<vector<Edge> > g(n + 1);   // original graph
    vector<vector<Edge> > rg(n + 1);  // reversed graph

    for (int i = 0; i < m; ++i) {
        int a, b;
        ll t;
        cin >> a >> b >> t;
        if (a < 1 || a > n || b < 1 || b > n) continue;
        Edge e1;
        e1.to = b;
        e1.w = t;
        g[a].push_back(e1);
        Edge e2;
        e2.to = a;
        e2.w = t;
        rg[b].push_back(e2);
    }

    // dist from x to every node (party -> home direction)
    vector<ll> d1 = dijkstra(n, g, x);
    // dist from every node to x (home -> party direction)
    vector<ll> d2 = dijkstra(n, rg, x);

    ll best = 0;
    for (int i = 1; i <= n; ++i) {
        if (d1[i] >= INF || d2[i] >= INF) continue;
        ll total = d1[i] + d2[i];
        if (total > best) best = total;
    }

    cout << best << endl;
    return 0;
}
