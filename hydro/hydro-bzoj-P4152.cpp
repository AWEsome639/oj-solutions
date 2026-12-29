#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<ll> x(n + 1), y(n + 1);
    for (int i = 1; i <= n; i++) cin >> x[i] >> y[i];
    vector<vector<pair<int,ll>>> adj(n + 1);
    auto addEdge = [&](int u, int v) {
        if (u == v) return;
        ll w = min(llabs(x[u] - x[v]), llabs(y[u] - y[v]));
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 1);
    sort(ord.begin(), ord.end(), [&](int a, int b) { return x[a] != x[b] ? x[a] < x[b] : y[a] < y[b]; });
    for (int i = 0; i + 1 < n; i++) addEdge(ord[i], ord[i + 1]);
    sort(ord.begin(), ord.end(), [&](int a, int b) { return y[a] != y[b] ? y[a] < y[b] : x[a] < x[b]; });
    for (int i = 0; i + 1 < n; i++) addEdge(ord[i], ord[i + 1]);
    const ll INF = (ll)4e18;
    vector<ll> dist(n + 1, INF);
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
    dist[1] = 0;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d != dist[u]) continue;
        if (u == n) break;
        for (auto &e : adj[u]) {
            if (d + e.second < dist[e.first]) {
                dist[e.first] = d + e.second;
                pq.push({dist[e.first], e.first});
            }
        }
    }
    cout << dist[n] << "\n";
    return 0;
}
