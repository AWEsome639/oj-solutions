#include <bits/stdc++.h>
using namespace std;

// Edge structure: destination node and length
struct Edge {
    int to, len;
};

// For unordered edge key (u,v), always store as (min(u,v), max(u,v))
typedef pair<int, int> EdgeKey;

// Map from edge key to George's block interval [start, end)
map<EdgeKey, pair<int, int>> george_block;

// Custom hash for EdgeKey
struct EdgeKeyHash {
    size_t operator()(const EdgeKey& e) const {
        return (long long)e.first * 10007 + e.second;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    int A, B, K, G;
    cin >> A >> B >> K >> G;
    vector<int> george_route(G);
    for (int i = 0; i < G; ++i) {
        cin >> george_route[i];
    }

    // Build graph
    vector<vector<Edge>> adj(N + 1);
    map<EdgeKey, int> edge_len;
    for (int i = 0; i < M; ++i) {
        int u, v, l;
        cin >> u >> v >> l;
        adj[u].push_back({v, l});
        adj[v].push_back({u, l});
        edge_len[{min(u, v), max(u, v)}] = l;
    }

    // Compute George's block intervals
    int cur_time = 0;
    for (int i = 0; i + 1 < G; ++i) {
        int u = george_route[i];
        int v = george_route[i + 1];
        int l = edge_len[{min(u, v), max(u, v)}];
        george_block[{min(u, v), max(u, v)}] = {cur_time, cur_time + l};
        cur_time += l;
    }

    // Dijkstra: dist[u] = earliest time Luka can reach u
    vector<int> dist(N + 1, INT_MAX);
    typedef pair<int, int> State; // (arrival_time, node)
    priority_queue<State, vector<State>, greater<State>> pq;
    dist[A] = K;
    pq.push({K, A});

    while (!pq.empty()) {
        int t = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (t > dist[u]) continue;
        for (const Edge& e : adj[u]) {
            int v = e.to;
            int l = e.len;
            EdgeKey ek = {min(u, v), max(u, v)};
            int depart = t;
            auto it = george_block.find(ek);
            if (it != george_block.end()) {
                int s = it->second.first;
                int eblock = it->second.second;
                // If Luka would enter during George's block, must wait
                if (depart >= s && depart < eblock) {
                    depart = eblock;
                }
            }
            int arrive = depart + l;
            if (arrive < dist[v]) {
                dist[v] = arrive;
                pq.push({arrive, v});
            }
        }
    }

    cout << dist[B] - K << '\n';
    return 0;
}
