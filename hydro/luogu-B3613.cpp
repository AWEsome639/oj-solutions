#include <bits/stdc++.h>
using namespace std;

// Fast input-output
inline void fast_io() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}

int main() {
    fast_io();
    int T;
    cin >> T; // Number of test cases
    while (T--) {
        int n, m;
        cin >> n >> m; // Number of nodes and edges
        vector<vector<int>> adj(n + 1); // Adjacency list

        // Read edges
        for (int i = 0; i < m; ++i) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
        }

        // Process each node
        for (int i = 1; i <= n; ++i) {
            sort(adj[i].begin(), adj[i].end()); // Sort outgoing edges
            for (int v : adj[i]) {
                cout << v << " ";
            }
            cout << "\n"; // Newline for each node
        }
    }
    return 0;
}
