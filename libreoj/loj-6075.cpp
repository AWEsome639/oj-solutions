#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n, m, s, t;
vector<tuple<int,int,ll>> edges;
vector<vector<pair<int,ll>>> adj;
vector<char> inA;

ll dijkstra(bool restricted, ll c) {
    vector<ll> d(n + 1, LLONG_MAX);
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
    d[s] = 0;
    pq.push(make_pair(0, s));
    while (!pq.empty()) {
        pair<ll,int> top = pq.top(); pq.pop();
        ll du = top.first; int u = top.second;
        if (du != d[u]) continue;
        for (size_t i = 0; i < adj[u].size(); ++i) {
            int v = adj[u][i].first; ll w = adj[u][i].second;
            if (restricted && (!inA[u] || !inA[v])) continue;
            ll nd = du + w + c;
            if (nd < d[v]) {
                d[v] = nd;
                pq.push(make_pair(nd, v));
            }
        }
    }
    return d[t];
}

bool feasible(ll c) {
    ll a = dijkstra(false, c);
    ll b = dijkstra(true, c);
    return a == b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        cin >> n >> m >> s >> t;
        adj.assign(n + 1, {});
        edges.clear();
        for (int i = 0; i < m; ++i) {
            int u, v; ll w;
            cin >> u >> v >> w;
            adj[u].push_back(make_pair(v, w));
            adj[v].push_back(make_pair(u, w));
            edges.push_back(make_tuple(u, v, w));
        }
        int k;
        cin >> k;
        inA.assign(n + 1, 0);
        for (int i = 0; i < k; ++i) {
            int x; cin >> x; inA[x] = 1;
        }
        const ll HI = (ll)1e13;
        if (feasible(HI)) {
            cout << "Infinity\n";
            continue;
        }
        if (!feasible(0)) {
            cout << "Impossible\n";
            continue;
        }
        ll lo = 0, hi = HI;
        while (lo + 1 < hi) {
            ll mid = (lo + hi) / 2;
            if (feasible(mid)) lo = mid; else hi = mid;
        }
        cout << lo << '\n';
    }
    return 0;
}
// Time: O(T * log(HI) * m log n), Memory: O(n+m)
