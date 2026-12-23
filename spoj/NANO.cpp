#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        long long t0;
        int N, M;
        scanf("%lld %d %d", &t0, &N, &M);
        vector<vector<pair<int,int>>> adj(N);
        for (int i = 0; i < M; ++i) {
            int u, v, d;
            scanf("%d %d %d", &u, &v, &d);
            adj[u].push_back({v, d});
        }
        const double INF = 1e100;
        vector<double> dist(N, INF);
        priority_queue<pair<double,int>, vector<pair<double,int>>, greater<pair<double,int>>> pq;
        dist[0] = (double)t0;
        pq.push({dist[0], 0});
        while (!pq.empty()) {
            auto cur = pq.top(); pq.pop();
            double t = cur.first;
            int u = cur.second;
            if (t > dist[u] + 1e-12) continue;
            for (auto &e : adj[u]) {
                int v = e.first, d = e.second;
                double nt;
                if (d == 0) {
                    nt = t;
                } else {
                    double sd = sqrt((double)d);
                    double dep = max(t, sd);
                    nt = dep + (double)d / dep;
                }
                if (nt < dist[v] - 1e-12) {
                    dist[v] = nt;
                    pq.push({nt, v});
                }
            }
        }
        if (dist[N - 1] >= INF / 2) out += "Impossible\n";
        else {
            char buf[64];
            snprintf(buf, sizeof(buf), "%.12g\n", dist[N - 1]);
            out += buf;
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
