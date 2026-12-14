#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) return 0;

    vector<vector<int>> g(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    auto bfs = [&](int start, vector<int> &dist, vector<int> &parent) {
        dist.assign(n + 1, -1);
        parent.assign(n + 1, 0);
        queue<int> q;
        dist[start] = 0;
        q.push(start);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : g[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    parent[v] = u;
                    q.push(v);
                }
            }
        }
    };

    vector<int> dist, parent;

    bfs(1, dist, parent);
    int a = 1;
    for (int i = 1; i <= n; ++i) {
        if (dist[i] > dist[a]) a = i;
    }

    bfs(a, dist, parent);
    int b = 1;
    for (int i = 1; i <= n; ++i) {
        if (dist[i] > dist[b]) b = i;
    }

    int diameter = dist[b];

    vector<int> path;
    for (int x = b; ; x = parent[x]) {
        path.push_back(x);
        if (x == a) break;
    }

    int center = path[diameter / 2];

    vector<int> par(n + 1, -2), order;
    par[center] = 0;
    order.push_back(center);

    for (size_t i = 0; i < order.size(); ++i) {
        int u = order[i];
        for (int v : g[u]) {
            if (par[v] == -2) {
                par[v] = u;
                order.push_back(v);
            }
        }
    }

    vector<int> height(n + 1, 0);

    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];

        for (int v : g[u]) {
            if (par[v] == u) {
                height[u] = max(height[u], height[v] + 1);
            }
        }
    }

    vector<int> allHeights;
    allHeights.reserve(n);

    for (int i = 1; i <= n; ++i) {
        allHeights.push_back(height[i]);
    }

    sort(allHeights.begin(), allHeights.end(), greater<int>());

    cout << allHeights[k] + 1 << '\n';

    return 0;
}
