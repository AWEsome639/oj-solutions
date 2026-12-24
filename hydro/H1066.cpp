#include <bits/stdc++.h>
// Dijkstra's algorithm for single-source shortest paths
using namespace std;

typedef long long ll;
const ll INF = 1LL << 60;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s;
    cin >> n >> m >> s;

    // adjacency list: adj[u] = vector of pairs (v, w)
    vector<vector<pair<int, int>>> adj(n + 1);

    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].emplace_back(v, w);
    }

    // distance array
    vector<ll> dist(n + 1, INF);
    dist[s] = 0;

    // min-heap: (distance, node)
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    pq.emplace(0, s);

    while (!pq.empty()) {
        ll d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        // If we have already found a better path, skip
        if (d > dist[u]) continue;

        for (const auto& edge : adj[u]) {
            int v = edge.first;
            int w = edge.second;
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                pq.emplace(dist[v], v);
            }
        }
    }

    // Output distances from s to each node 1..n
    for (int i = 1; i <= n; ++i) {
        cout << dist[i];
        if (i != n) cout << ' ';
    }
    cout << '\n';

    return 0;
}
