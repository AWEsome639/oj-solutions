#include <bits/stdc++.h>
using namespace std;

// Check if the graph is connected using BFS
bool is_connected(const vector<vector<int>>& adj, int N) {
    vector<bool> visited(N, false);
    queue<int> q;
    // Find the first vertex with degree > 0 to start BFS
    int start = -1;
    for (int i = 0; i < N; ++i) {
        if (!adj[i].empty()) {
            start = i;
            break;
        }
    }
    if (start == -1) return false; // No edges in the graph
    q.push(start);
    visited[start] = true;
    int cnt = 1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
                ++cnt;
            }
        }
    }
    // All vertices with degree > 0 must be visited
    for (int i = 0; i < N; ++i) {
        if (!adj[i].empty() && !visited[i]) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    vector<vector<int>> adj(N);
    vector<int> deg(N, 0);

    for (int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v; // 0-based indexing
        adj[u].push_back(v);
        adj[v].push_back(u);
        deg[u]++;
        deg[v]++;
    }

    // Path graph must have exactly N-1 edges
    if (M != N - 1) {
        cout << "No\n";
        return 0;
    }

    // Check degrees: exactly two vertices with degree 1, rest with degree 2
    int deg1 = 0, deg2 = 0;
    for (int i = 0; i < N; ++i) {
        if (deg[i] == 1) deg1++;
        else if (deg[i] == 2) deg2++;
        else if (deg[i] == 0) {
            // Isolated vertex, not a path
            cout << "No\n";
            return 0;
        } else {
            // Degree > 2, not a path
            cout << "No\n";
            return 0;
        }
    }
    if (deg1 != 2 || deg2 != N - 2) {
        cout << "No\n";
        return 0;
    }

    // Check if the graph is connected
    if (!is_connected(adj, N)) {
        cout << "No\n";
        return 0;
    }

    cout << "Yes\n";
    return 0;
}
