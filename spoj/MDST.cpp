#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<vector<int>> adj(n + 1);
        for (int i = 1; i <= n; ++i) {
            int idx, m;
            cin >> idx >> m;
            for (int j = 0; j < m; ++j) {
                int v;
                cin >> v;
                adj[idx].push_back(v);
            }
        }

        // BFS from every vertex
        vector<vector<int>> dist(n + 1, vector<int>(n + 1, -1));
        for (int s = 1; s <= n; ++s) {
            queue<int> q;
            q.push(s);
            dist[s][s] = 0;
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (int v : adj[u]) {
                    if (dist[s][v] == -1) {
                        dist[s][v] = dist[s][u] + 1;
                        q.push(v);
                    }
                }
            }
        }

        int ans = INT_MAX;

        // Vertex candidates: 2 * ecc(v)
        for (int v = 1; v <= n; ++v) {
            int ecc = 0;
            for (int u = 1; u <= n; ++u) {
                ecc = max(ecc, dist[v][u]);
            }
            ans = min(ans, 2 * ecc);
        }

        // Edge candidates: 2 * max_x min(dist[u][x], dist[v][x]) + 1
        // Use set to avoid duplicate edges
        set<pair<int,int>> edges;
        for (int u = 1; u <= n; ++u) {
            for (int v : adj[u]) {
                if (u < v) edges.insert({u, v});
            }
        }

        for (auto &e : edges) {
            int u = e.first, v = e.second;
            int best = 0;
            for (int x = 1; x <= n; ++x) {
                int d = min(dist[u][x], dist[v][x]);
                best = max(best, d);
            }
            ans = min(ans, 2 * best + 1);
        }

        cout << ans << "\n";
    }

    return 0;
}
