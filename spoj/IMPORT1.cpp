#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    long long w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    cout << fixed << setprecision(3);
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<vector<Edge>> g(n + 1);
        for (int i = 0; i < m; ++i) {
            int a, b;
            long long c;
            cin >> a >> b >> c;
            g[a].push_back({b, c});
            g[b].push_back({a, c});
        }
        vector<long double> importance(n + 1, 0.0L);
        for (int s = 1; s <= n; ++s) {
            vector<long long> dist(n + 1, LLONG_MAX);
            vector<long double> sigma(n + 1, 0.0L);
            dist[s] = 0;
            sigma[s] = 1.0L;
            priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
            pq.push({0, s});
            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();
                if (d != dist[u]) continue;
                for (const auto &e : g[u]) {
                    int v = e.to;
                    long long nd = d + e.w;
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        pq.push({nd, v});
                    }
                }
            }
            vector<int> order(n);
            iota(order.begin(), order.end(), 1);
            sort(order.begin(), order.end(), [&](int a, int b) {
                return dist[a] < dist[b];
            });
            for (int v : order) {
                for (const auto &e : g[v]) {
                    int to = e.to;
                    if (dist[v] + e.w == dist[to]) {
                        sigma[to] += sigma[v];
                    }
                }
            }
            vector<long double> delta(n + 1, 0.0L);
            for (int i = n - 1; i >= 0; --i) {
                int w = order[i];
                if (w == s) continue;
                for (const auto &e : g[w]) {
                    int v = e.to;
                    if (dist[v] + e.w == dist[w]) {
                        delta[v] += (sigma[v] / sigma[w]) * (1.0L + delta[w]);
                    }
                }
                importance[w] += delta[w];
            }
        }
        for (int i = 1; i <= n; ++i) {
            cout << (double)importance[i] << "\n";
        }
    }
    return 0;
}
