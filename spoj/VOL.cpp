#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to, rev;
    long long cap, cost;
};

class MinCostMaxFlow {
public:
    int n;
    vector<vector<Edge>> graph;
    vector<long long> potential, dist;
    vector<int> prevv, preve;

    MinCostMaxFlow(int n) : n(n), graph(n), potential(n, 0), dist(n), prevv(n), preve(n) {}

    void add_edge(int from, int to, long long cap, long long cost) {
        graph[from].push_back({to, (int)graph[to].size(), cap, cost});
        graph[to].push_back({from, (int)graph[from].size() - 1, 0, -cost});
    }

    long long min_cost_flow(int s, int t, long long maxf) {
        long long res = 0;
        while (maxf > 0) {
            priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
            fill(dist.begin(), dist.end(), LLONG_MAX);
            dist[s] = 0;
            pq.push({0, s});
            while (!pq.empty()) {
                auto p = pq.top(); pq.pop();
                int v = p.second;
                if (dist[v] < p.first) continue;
                for (int i = 0; i < (int)graph[v].size(); i++) {
                    Edge &e = graph[v][i];
                    if (e.cap > 0 && dist[e.to] > dist[v] + e.cost + potential[v] - potential[e.to]) {
                        dist[e.to] = dist[v] + e.cost + potential[v] - potential[e.to];
                        prevv[e.to] = v;
                        preve[e.to] = i;
                        pq.push({dist[e.to], e.to});
                    }
                }
            }
            if (dist[t] == LLONG_MAX) return -1; // no path
            for (int v = 0; v < n; v++) {
                if (dist[v] < LLONG_MAX) potential[v] += dist[v];
            }
            long long d = maxf;
            for (int v = t; v != s; v = prevv[v]) {
                d = min(d, graph[prevv[v]][preve[v]].cap);
            }
            maxf -= d;
            res += d * potential[t];
            for (int v = t; v != s; v = prevv[v]) {
                Edge &e = graph[prevv[v]][preve[v]];
                e.cap -= d;
                graph[v][e.rev].cap += d;
            }
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    while (cin >> N >> M) {
        vector<long long> A(N + 1);
        for (int i = 1; i <= N; i++) cin >> A[i];

        // nodes: 0..N (day nodes), plus SS=N+1, TT=N+2
        int V = N + 3;
        int SS = N + 1, TT = N + 2;
        MinCostMaxFlow mcmf(V);

        vector<long long> d(V, 0);
        const long long INF = LLONG_MAX / 4;

        // day edges (i-1 -> i) with lower bound A[i]
        for (int i = 1; i <= N; i++) {
            // lower bound A[i] on edge (i-1 -> i)
            d[i - 1] -= A[i];
            d[i] += A[i];
            // residual edge with cap INF (we use total supply as cap)
            mcmf.add_edge(i - 1, i, INF, 0);
        }

        // volunteer edges (T -> S-1) with cost C
        for (int j = 0; j < M; j++) {
            int S, T;
            long long C;
            cin >> S >> T >> C;
            mcmf.add_edge(T, S - 1, INF, C);
        }

        long long total_supply = 0;
        for (int v = 0; v < V; v++) {
            if (d[v] > 0) {
                mcmf.add_edge(SS, v, d[v], 0);
                total_supply += d[v];
            } else if (d[v] < 0) {
                mcmf.add_edge(v, TT, -d[v], 0);
            }
        }

        long long ans = 0;
        if (total_supply > 0) {
            ans = mcmf.min_cost_flow(SS, TT, total_supply);
        }
        cout << ans << "\n";
    }
    return 0;
}
