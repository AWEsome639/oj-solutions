#include <bits/stdc++.h>
using namespace std;

int n, m;
struct Edge { int to; double w; };
vector<vector<Edge>> g;

bool negCycle(double lambda) {
    vector<double> dist(n + 3, 0);
    vector<int> cnt(n + 3, 0), inq(n + 3, 1);
    queue<int> q;
    for (int i = 1; i <= n + 2; ++i) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop(); inq[u] = 0;
        for (auto &e : g[u]) {
            double w = e.w - lambda;
            if (dist[e.to] > dist[u] + w + 1e-12) {
                dist[e.to] = dist[u] + w;
                cnt[e.to] = cnt[u] + 1;
                if (cnt[e.to] >= n + 2) return true;
                if (!inq[e.to]) { q.push(e.to); inq[e.to] = 1; }
            }
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    g.assign(n + 3, {});
    for (int i = 0; i < m; ++i) {
        int u, v, a, b, c, d;
        cin >> u >> v >> a >> b >> c >> d;
        if (c > 0) g[u].push_back({v, (double)(a - d)});
        g[v].push_back({u, (double)(b + d)});
    }
    double lo = -2000, hi = 2000;
    for (int it = 0; it < 60; ++it) {
        double mid = (lo + hi) / 2;
        if (negCycle(mid)) hi = mid;
        else lo = mid;
    }
    double ans = -lo;
    cout << fixed << setprecision(2) << ans << '\n';
    return 0;
}
// Time: O(log V * SPFA), Memory: O(n+m)
