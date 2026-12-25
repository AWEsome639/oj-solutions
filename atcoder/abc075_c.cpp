#include <bits/stdc++.h>
using namespace std;

// Function to check if the graph is connected using BFS
bool is_connected(int N, const vector<vector<int>>& adj, int skip_u = -1, int skip_v = -1) {
    vector<bool> visited(N, false);
    queue<int> q;
    q.push(0);
    visited[0] = true;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            // Skip the edge to be removed
            if ((u == skip_u && v == skip_v) || (u == skip_v && v == skip_u)) continue;
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
    // Check if all nodes are visited
    for (int i = 0; i < N; ++i) {
        if (!visited[i]) return false;
    }
    return true;
}

int main() {
    // Read input
    int N, M;
    cin >> N >> M;
    vector<pair<int, int>> edges(M);
    vector<vector<int>> adj(N);
    for (int i = 0; i < M; ++i) {
        int a, b;
        cin >> a >> b;
        --a; --b; // 0-based indexing
        edges[i] = {a, b};
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    int bridge_count = 0;
    for (int i = 0; i < M; ++i) {
        int u = edges[i].first;
        int v = edges[i].second;
        // Remove edge (u, v) and check connectivity
        // Build adjacency list without edge (u, v)
        vector<vector<int>> new_adj = adj;
        // Remove v from u's list
        new_adj[u].erase(remove(new_adj[u].begin(), new_adj[u].end(), v), new_adj[u].end());
        // Remove u from v's list
        new_adj[v].erase(remove(new_adj[v].begin(), new_adj[v].end(), u), new_adj[v].end());
        if (!is_connected(N, new_adj)) {
            ++bridge_count;
        }
    }
    cout << bridge_count << endl;
    return 0;
}
