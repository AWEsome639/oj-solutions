#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    while (cin >> N && N != 0) {
        vector<int> d(N * N);
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                cin >> d[i * N + j];
            }
        }

        bool ok = true;

        // Check diagonal and symmetry
        for (int i = 0; i < N && ok; ++i) {
            if (d[i * N + i] != 0) ok = false;
            for (int j = i + 1; j < N; ++j) {
                if (d[i * N + j] != d[j * N + i]) ok = false;
                if (d[i * N + j] <= 0) ok = false;
            }
        }
        if (!ok) {
            cout << "false\n";
            continue;
        }

        // Prim's MST O(N^2)
        const int INF = 1e9;
        vector<int> dist(N, INF);
        vector<int> parent(N, -1);
        vector<bool> used(N, false);
        dist[0] = 0;

        vector<vector<pair<int,int>>> tree(N); // adjacency list of MST

        for (int iter = 0; iter < N; ++iter) {
            int u = -1;
            int best = INF;
            for (int v = 0; v < N; ++v) {
                if (!used[v] && dist[v] < best) {
                    best = dist[v];
                    u = v;
                }
            }
            if (u == -1) break; // should not happen for connected graph
            used[u] = true;
            if (parent[u] != -1) {
                int w = d[u * N + parent[u]];
                tree[u].push_back({parent[u], w});
                tree[parent[u]].push_back({u, w});
            }
            for (int v = 0; v < N; ++v) {
                if (!used[v] && d[u * N + v] < dist[v]) {
                    dist[v] = d[u * N + v];
                    parent[v] = u;
                }
            }
        }

        // Verify all pairs: max edge on tree path equals d[i][j]
        for (int src = 0; src < N && ok; ++src) {
            vector<int> pathMax(N, -1);
            queue<int> q;
            q.push(src);
            pathMax[src] = 0;
            while (!q.empty()) {
                int u = q.front(); q.pop();
                for (auto &e : tree[u]) {
                    int v = e.first;
                    int w = e.second;
                    if (pathMax[v] == -1) {
                        pathMax[v] = max(pathMax[u], w);
                        q.push(v);
                    }
                }
            }
            for (int v = 0; v < N; ++v) {
                if (pathMax[v] != d[src * N + v]) {
                    ok = false;
                    break;
                }
            }
        }

        cout << (ok ? "true" : "false") << "\n";
    }

    return 0;
}
