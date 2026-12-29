#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<vector<pair<int, long long>>> adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        long long l;
        cin >> a >> b >> l;
        adj[a].push_back({b, l});
        adj[b].push_back({a, l});
    }

    vector<int> parent(n + 1, 0);
    vector<int> depth(n + 1, 0);
    vector<long long> dist(n + 1, 0);

    // iterative DFS/BFS from root 1
    vector<bool> visited(n + 1, false);
    queue<int> que;
    que.push(1);
    visited[1] = true;
    parent[1] = 0;
    depth[1] = 0;
    dist[1] = 0;

    while (!que.empty()) {
        int u = que.front();
        que.pop();
        for (auto &edge : adj[u]) {
            int v = edge.first;
            long long w = edge.second;
            if (!visited[v]) {
                visited[v] = true;
                parent[v] = u;
                depth[v] = depth[u] + 1;
                dist[v] = dist[u] + w;
                que.push(v);
            }
        }
    }

    while (q--) {
        int u, v;
        cin >> u >> v;
        int x = u, y = v;
        // bring to same depth
        while (depth[x] > depth[y]) {
            x = parent[x];
        }
        while (depth[y] > depth[x]) {
            y = parent[y];
        }
        // climb together
        while (x != y) {
            x = parent[x];
            y = parent[y];
        }
        int lca = x;
        long long ans = dist[u] + dist[v] - 2LL * dist[lca];
        cout << ans << '\n';
    }

    return 0;
}
