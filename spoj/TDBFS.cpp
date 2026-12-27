#include <bits/stdc++.h>
using namespace std;

// DFS traversal
void dfs(int v, const vector<vector<int>>& adj, vector<bool>& vis, vector<int>& order) {
    vis[v] = true;
    order.push_back(v);
    for (int u : adj[v]) {
        if (!vis[u]) {
            dfs(u, adj, vis, order);
        }
    }
}

// BFS traversal
void bfs(int v, const vector<vector<int>>& adj, vector<bool>& vis, vector<int>& order) {
    queue<int> q;
    vis[v] = true;
    q.push(v);
    while (!q.empty()) {
        int cur = q.front(); q.pop();
        order.push_back(cur);
        for (int u : adj[cur]) {
            if (!vis[u]) {
                vis[u] = true;
                q.push(u);
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    for (int graph_num = 1; graph_num <= t; ++graph_num) {
        int n;
        cin >> n;
        vector<vector<int>> adj(n + 1); // 1-based
        for (int i = 1; i <= n; ++i) {
            int idx, m;
            cin >> idx >> m;
            adj[idx].resize(m);
            for (int j = 0; j < m; ++j) {
                cin >> adj[idx][j];
            }
        }
        cout << "graph " << graph_num << '\n';
        while (true) {
            int v, typ;
            cin >> v >> typ;
            if (v == 0 && typ == 0) break;
            vector<bool> vis(n + 1, false);
            vector<int> order;
            if (typ == 0) {
                dfs(v, adj, vis, order);
            } else {
                bfs(v, adj, vis, order);
            }
            for (size_t i = 0; i < order.size(); ++i) {
                if (i) cout << ' ';
                cout << order[i];
            }
            cout << '\n';
        }
    }
    return 0;
}
