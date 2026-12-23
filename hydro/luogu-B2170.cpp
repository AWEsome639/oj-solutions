#include <bits/stdc++.h>
// Tree Depth Calculation
// Input: n nodes, n-1 edges (undirected), root is node 1
// Output: depth of each node (1-based), space separated

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> adj(n + 1); // adjacency list, 1-based

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> depth(n + 1, 0); // depth[0] unused, depth[1] = 1
    queue<int> q;
    depth[1] = 1;
    q.push(1);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (depth[v] == 0) { // not visited
                depth[v] = depth[u] + 1;
                q.push(v);
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        cout << depth[i];
        if (i != n) cout << ' ';
    }
    cout << '\n';

    return 0;
}
