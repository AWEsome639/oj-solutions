#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, p, a, b;
    string out;
    char buf[64];
    while (scanf("%d %d %d %d %d", &n, &m, &p, &a, &b) == 5) {
        if (n == 0 && m == 0 && p == 0 && a == 0 && b == 0) break;
        vector<int> t(n);
        for (int i = 0; i < n; ++i) scanf("%d", &t[i]);
        vector<vector<pair<int,int>>> adj(m);
        for (int i = 0; i < p; ++i) {
            int x, y, z;
            scanf("%d %d %d", &x, &y, &z);
            --x; --y;
            adj[x].push_back({y, z});
            adj[y].push_back({x, z});
        }
        --a; --b;
        int masks = 1 << n;
        const double INF = 1e100;
        vector<double> dist(masks * m, INF);
        priority_queue<pair<double, int>, vector<pair<double,int>>, greater<pair<double,int>>> pq;
        dist[a] = 0.0; // mask 0, city a
        pq.push({0.0, a});
        while (!pq.empty()) {
            double d = pq.top().first; int state = pq.top().second; pq.pop();
            if (d > dist[state] + 1e-12) continue;
            int mask = state / m;
            int city = state % m;
            for (int i = 0; i < n; ++i) {
                if (mask & (1 << i)) continue;
                int nmask = mask | (1 << i);
                double inv = 1.0 / t[i];
                for (auto &e : adj[city]) {
                    int v = e.first, w = e.second;
                    int nstate = nmask * m + v;
                    double nd = d + w * inv;
                    if (nd < dist[nstate] - 1e-12) {
                        dist[nstate] = nd;
                        pq.push({nd, nstate});
                    }
                }
            }
        }
        double ans = INF;
        for (int mask = 0; mask < masks; ++mask) ans = min(ans, dist[mask * m + b]);
        if (ans >= INF / 2) out += "Impossible\n";
        else { snprintf(buf, sizeof(buf), "%.3f\n", ans); out += buf; }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
