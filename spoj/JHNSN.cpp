#include <bits/stdc++.h>
using namespace std;

const long long INF = 4e18;

struct Edge {
    int to;
    long long w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    for (int g = 1; g <= t; ++g) {
        int n, m;
        cin >> n >> m;
        vector<vector<Edge>> adj(n + 1);
        vector<tuple<int,int,long long>> edges;
        for (int i = 0; i < m; ++i) {
            int u, v;
            long long w;
            cin >> u >> v >> w;
            adj[u].push_back({v, w});
            edges.emplace_back(u, v, w);
        }

        // Bellman-Ford from virtual source 0 (edges 0->i with weight 0)
        vector<long long> h(n + 1, 0);
        bool negCycle = false;
        for (int iter = 0; iter < n; ++iter) {
            bool changed = false;
            // relax edges from virtual source
            for (int v = 1; v <= n; ++v) {
                if (h[v] > 0) {
                    h[v] = 0;
                    changed = true;
                }
            }
            // relax original edges
            for (auto &e : edges) {
                int u, v;
                long long w;
                tie(u, v, w) = e;
                if (h[u] != INF && h[v] > h[u] + w) {
                    h[v] = h[u] + w;
                    changed = true;
                }
            }
            if (!changed) break;
            if (iter == n - 1 && changed) {
                negCycle = true;
            }
        }

        if (negCycle) {
            cout << "graph " << g << " no\n";
            continue;
        }

        // reweight edges
        vector<vector<Edge>> radj(n + 1);
        for (auto &e : edges) {
            int u, v;
            long long w;
            tie(u, v, w) = e;
            long long nw = w + h[u] - h[v];
            radj[u].push_back({v, nw});
        }

        // Dijkstra from each source
        vector<vector<long long>> dist(n + 1, vector<long long>(n + 1, INF));
        for (int s = 1; s <= n; ++s) {
            priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
            dist[s][s] = 0;
            pq.push({0, s});
            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();
                if (d != dist[s][u]) continue;
                for (auto &e : radj[u]) {
                    int v = e.to;
                    long long nd = d + e.w;
                    if (nd < dist[s][v]) {
                        dist[s][v] = nd;
                        pq.push({nd, v});
                    }
                }
            }
        }

        cout << "graph " << g << " yes\n";
        for (int i = 1; i <= n; ++i) {
            cout << h[i] << (i == n ? " 0\n" : " ");
        }
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (dist[i][j] == INF) {
                    cout << "#";
                } else {
                    long long orig = dist[i][j] - h[i] + h[j];
                    cout << orig;
                }
                if (j < n) cout << " ";
            }
            cout << "\n";
        }
    }
    return 0;
}
