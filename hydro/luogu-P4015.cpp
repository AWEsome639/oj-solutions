#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to, rev, cap;
    long long cost;
    Edge(int to, int rev, int cap, long long cost) : to(to), rev(rev), cap(cap), cost(cost) {}
};

class MinCostMaxFlow {
public:
    int N;
    vector<vector<Edge>> G;
    vector<long long> h, dist;
    vector<int> prevv, preve;

    MinCostMaxFlow(int n) : N(n), G(n), h(n, 0), dist(n), prevv(n), preve(n) {}

    void add_edge(int from, int to, int cap, long long cost) {
        G[from].push_back(Edge(to, (int)G[to].size(), cap, cost));
        G[to].push_back(Edge(from, (int)G[from].size() - 1, 0, -cost));
    }

    long long min_cost_flow(int s, int t, int f) {
        long long res = 0;
        fill(h.begin(), h.end(), 0);
        while (f > 0) {
            priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
            fill(dist.begin(), dist.end(), LLONG_MAX);
            dist[s] = 0;
            pq.push({0, s});
            while (!pq.empty()) {
                auto p = pq.top(); pq.pop();
                int v = p.second;
                if (dist[v] < p.first) continue;
                for (int i = 0; i < (int)G[v].size(); i++) {
                    Edge &e = G[v][i];
                    if (e.cap > 0 && dist[e.to] > dist[v] + e.cost + h[v] - h[e.to]) {
                        dist[e.to] = dist[v] + e.cost + h[v] - h[e.to];
                        prevv[e.to] = v;
                        preve[e.to] = i;
                        pq.push({dist[e.to], e.to});
                    }
                }
            }
            if (dist[t] == LLONG_MAX) return -1;
            for (int v = 0; v < N; v++) {
                if (dist[v] < LLONG_MAX) h[v] += dist[v];
            }
            int d = f;
            for (int v = t; v != s; v = prevv[v]) {
                d = min(d, G[prevv[v]][preve[v]].cap);
            }
            f -= d;
            res += (long long)d * h[t];
            for (int v = t; v != s; v = prevv[v]) {
                Edge &e = G[prevv[v]][preve[v]];
                e.cap -= d;
                G[v][e.rev].cap += d;
            }
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    cin >> m >> n;
    vector<int> a(m), b(n);
    for (int i = 0; i < m; i++) cin >> a[i];
    for (int j = 0; j < n; j++) cin >> b[j];

    vector<vector<long long>> c(m, vector<long long>(n));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> c[i][j];
        }
    }

    int S = 0;
    int T = m + n + 1;
    int total = 0;
    for (int i = 0; i < m; i++) total += a[i];

    // min cost
    MinCostMaxFlow mcmf_min(T + 1);
    for (int i = 0; i < m; i++) {
        mcmf_min.add_edge(S, 1 + i, a[i], 0);
    }
    for (int j = 0; j < n; j++) {
        mcmf_min.add_edge(1 + m + j, T, b[j], 0);
    }
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            mcmf_min.add_edge(1 + i, 1 + m + j, INT_MAX, c[i][j]);
        }
    }
    long long min_cost = mcmf_min.min_cost_flow(S, T, total);

    // max cost: negate costs
    MinCostMaxFlow mcmf_max(T + 1);
    for (int i = 0; i < m; i++) {
        mcmf_max.add_edge(S, 1 + i, a[i], 0);
    }
    for (int j = 0; j < n; j++) {
        mcmf_max.add_edge(1 + m + j, T, b[j], 0);
    }
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            mcmf_max.add_edge(1 + i, 1 + m + j, INT_MAX, -c[i][j]);
        }
    }
    long long max_cost = -mcmf_max.min_cost_flow(S, T, total);

    cout << min_cost << "\n" << max_cost << "\n";

    return 0;
}
