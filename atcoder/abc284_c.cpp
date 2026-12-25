#include <bits/stdc++.h>
using namespace std;

// Function to perform DFS and mark all reachable vertices from v
void dfs(int v, const vector<vector<int>>& adj, vector<bool>& visited) {
    visited[v] = true;
    for (int u : adj[v]) {
        if (!visited[u]) {
            dfs(u, adj, visited);
        }
    }
}

int main() {
    int N, M;
    cin >> N >> M;
    // Adjacency list for the graph, 1-based indexing
    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<bool> visited(N + 1, false);
    int components = 0;
    // For each vertex, if not visited, start a DFS and count a new component
    for (int i = 1; i <= N; ++i) {
        if (!visited[i]) {
            ++components;
            dfs(i, adj, visited);
        }
    }
    cout << components << endl;
    return 0;
}
