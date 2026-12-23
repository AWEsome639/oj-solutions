#include <bits/stdc++.h>
using namespace std;
struct MinCostMaxFlow {
    struct Edge { int to, rev, cap, cost; };
    int n;
    vector<vector<Edge>> g;
    MinCostMaxFlow(int n_) : n(n_), g(n_) {}
    void addEdge(int s, int t, int cap, int cost) {
        Edge a{t, (int)g[t].size(), cap, cost};
        Edge b{s, (int)g[s].size(), 0, -cost};
        g[s].push_back(a);
        g[t].push_back(b);
    }
    pair<int,long long> minCostFlow(int s, int t, int maxf) {
        const int INF = 1e9;
        int flow = 0;
        long long cost = 0;
        vector<int> pot(n, 0), dist(n), pv(n), pe(n);
        while (flow < maxf) {
            fill(dist.begin(), dist.end(), INF);
            dist[s] = 0;
            priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
            pq.push({0, s});
            while (!pq.empty()) {
                auto pr = pq.top(); pq.pop();
                int d = pr.first, v = pr.second;
                if (d != dist[v]) continue;
                for (int i = 0; i < (int)g[v].size(); ++i) {
                    const Edge &e = g[v][i];
                    if (e.cap <= 0) continue;
                    int nd = d + e.cost + pot[v] - pot[e.to];
                    if (nd < dist[e.to]) {
                        dist[e.to] = nd;
                        pv[e.to] = v;
                        pe[e.to] = i;
                        pq.push({nd, e.to});
                    }
                }
            }
            if (dist[t] == INF) break;
            for (int v = 0; v < n; ++v) if (dist[v] < INF) pot[v] += dist[v];
            int add = maxf - flow;
            for (int v = t; v != s; v = pv[v]) add = min(add, g[pv[v]][pe[v]].cap);
            flow += add;
            cost += 1LL * add * pot[t];
            for (int v = t; v != s; v = pv[v]) {
                Edge &e = g[pv[v]][pe[v]];
                e.cap -= add;
                g[v][e.rev].cap += add;
            }
        }
        return {flow, cost};
    }
};
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n, d;
        scanf("%d %d", &n, &d);
        vector<int> a(n), v(n);
        int minA = INT_MAX, maxA = INT_MIN;
        for (int i = 0; i < n; ++i) {
            scanf("%d", &a[i]);
            minA = min(minA, a[i]);
            maxA = max(maxA, a[i]);
        }
        for (int i = 0; i < n; ++i) scanf("%d", &v[i]);
        int lo = minA - d, hi = maxA + d;
        int K = hi - lo + 1;
        int S = 0, doorBase = 1, keyBase = 1 + n, sink = keyBase + K;
        MinCostMaxFlow mcmf(sink + 1);
        for (int i = 0; i < n; ++i) mcmf.addEdge(S, doorBase + i, 1, 0);
        for (int i = 0; i < n; ++i) {
            for (int k = 0; k < K; ++k) {
                int x = lo + k;
                int diff = abs(x - a[i]);
                int cost = (diff + v[i] - 1) / v[i];
                mcmf.addEdge(doorBase + i, keyBase + k, 1, cost);
            }
        }
        for (int k = 0; k < K; ++k) mcmf.addEdge(keyBase + k, sink, 1, 0);
        auto res = mcmf.minCostFlow(S, sink, d);
        printf("%lld\n", res.second);
    }
    return 0;
}
