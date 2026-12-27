#include <bits/stdc++.h>
using namespace std;

// Dijkstra's algorithm to find shortest path from src to dest
int dijkstra(const vector<vector<pair<int, int>>> &adj, int src, int dest) {
    int n = adj.size();
    vector<int> dist(n, INT_MAX);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        int d = pq.top().first, u = pq.top().second;
        pq.pop();
        if (u == dest) return d;
        if (d > dist[u]) continue;
        for (auto &edge : adj[u]) {
            int v = edge.first, cost = edge.second;
            if (dist[v] > dist[u] + cost) {
                dist[v] = dist[u] + cost;
                pq.push({dist[v], v});
            }
        }
    }
    return -1; // unreachable
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int s;
    cin >> s;
    while (s--) {
        int n;
        while (!(cin >> n)) cin.clear(), cin.ignore(1000, '\n'); // skip empty lines

        unordered_map<string, int> name2idx;
        vector<vector<pair<int, int>>> adj(n);

        for (int i = 0; i < n; ++i) {
            string name;
            while (!(cin >> name)) cin.clear(), cin.ignore(1000, '\n');
            name2idx[name] = i;
            int p;
            while (!(cin >> p)) cin.clear(), cin.ignore(1000, '\n');
            for (int j = 0; j < p; ++j) {
                int nr, cost;
                while (!(cin >> nr >> cost)) cin.clear(), cin.ignore(1000, '\n');
                adj[i].emplace_back(nr - 1, cost);
            }
        }

        int r;
        while (!(cin >> r)) cin.clear(), cin.ignore(1000, '\n');
        for (int i = 0; i < r; ++i) {
            string src_name, dest_name;
            while (!(cin >> src_name >> dest_name)) cin.clear(), cin.ignore(1000, '\n');
            int src = name2idx[src_name], dest = name2idx[dest_name];
            cout << dijkstra(adj, src, dest) << '\n';
        }
    }
    return 0;
}
