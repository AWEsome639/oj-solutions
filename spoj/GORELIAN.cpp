#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;
const int BLOCK = 2520;

struct Edge {
    int to;
    long long w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    while (cin >> n >> m && (n || m)) {
        int V = (n + 1) * (m + 1);
        vector<vector<Edge>> g(V);

        auto id = [&](int r, int c) {
            return r * (m + 1) + c;
        };

        // read EW rows
        for (int r = 0; r <= n; ++r) {
            for (int c = 0; c < m; ++c) {
                int v;
                char sym;
                cin >> v >> sym;
                if (v == 0) continue;
                long long w = BLOCK / v;
                int u = id(r, c);
                int vv = id(r, c + 1);
                if (sym == '*') {
                    g[u].push_back({vv, w});
                    g[vv].push_back({u, w});
                } else if (sym == '>') {
                    g[u].push_back({vv, w});
                } else if (sym == '<') {
                    g[vv].push_back({u, w});
                }
            }
            if (r < n) {
                for (int c = 0; c <= m; ++c) {
                    int v;
                    char sym;
                    cin >> v >> sym;
                    if (v == 0) continue;
                    long long w = BLOCK / v;
                    int u = id(r, c);
                    int vv = id(r + 1, c);
                    if (sym == '*') {
                        g[u].push_back({vv, w});
                        g[vv].push_back({u, w});
                    } else if (sym == 'v') {
                        g[u].push_back({vv, w});
                    } else if (sym == '^') {
                        g[vv].push_back({u, w});
                    }
                }
            }
        }

        int src = id(0, 0);
        int dst = id(n, m);
        vector<long long> dist(V, INF);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
        dist[src] = 0;
        pq.push({0, src});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d != dist[u]) continue;
            for (auto &e : g[u]) {
                if (dist[e.to] > d + e.w) {
                    dist[e.to] = d + e.w;
                    pq.push({dist[e.to], e.to});
                }
            }
        }

        if (dist[dst] == INF) {
            cout << "Holiday\n";
        } else {
            cout << dist[dst] << " blips\n";
        }
    }

    return 0;
}
