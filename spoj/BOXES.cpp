#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to, rev, cap;
    long long cost;
};

class MinCostMaxFlow {
public:
    int N;
    vector<vector<Edge>> G;
    vector<long long> pot, dist;
    vector<int> prevv, preve;

    MinCostMaxFlow(int n) : N(n), G(n), pot(n, 0), dist(n), prevv(n), preve(n) {}

    void add_edge(int from, int to, int cap, long long cost) {
        G[from].push_back({to, (int)G[to].size(), cap, cost});
        G[to].push_back({from, (int)G[from].size() - 1, 0, -cost});
    }

    long long min_cost_flow(int s, int t, int maxf) {
        long long res = 0;
        int flow = 0;
        while (flow < maxf) {
            fill(dist.begin(), dist.end(), LLONG_MAX);
            dist[s] = 0;
            priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
            pq.push({0, s});
            while (!pq.empty()) {
                auto p = pq.top(); pq.pop();
                int v = p.second;
                if (dist[v] < p.first) continue;
                for (int i = 0; i < (int)G[v].size(); ++i) {
                    Edge &e = G[v][i];
                    if (e.cap > 0 && dist[e.to] > dist[v] + e.cost + pot[v] - pot[e.to]) {
                        dist[e.to] = dist[v] + e.cost + pot[v] - pot[e.to];
                        prevv[e.to] = v;
                        preve[e.to] = i;
                        pq.push({dist[e.to], e.to});
                    }
                }
            }
            if (dist[t] == LLONG_MAX) break;
            for (int v = 0; v < N; ++v) {
                if (dist[v] < LLONG_MAX) pot[v] += dist[v];
            }
            int d = maxf - flow;
            for (int v = t; v != s; v = prevv[v]) {
                d = min(d, G[prevv[v]][preve[v]].cap);
            }
            flow += d;
            res += (long long)d * pot[t];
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
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        int B = 0;
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
            B += a[i];
        }
        if (B == 0) {
            cout << 0 << "\n";
            continue;
        }
        int S = n, T = n + 1;
        MinCostMaxFlow mcmf(n + 2);
        for (int i = 0; i < n; ++i) {
            if (a[i] > 0) mcmf.add_edge(S, i, a[i], 0);
            mcmf.add_edge(i, T, 1, 0);
        }
        if (n > 1) {
            for (int i = 0; i < n; ++i) {
                int j = (i + 1) % n;
                mcmf.add_edge(i, j, 1000000, 1);
                mcmf.add_edge(j, i, 1000000, 1);
            }
        }
        long long ans = mcmf.min_cost_flow(S, T, B);
        cout << ans << "\n";
    }
    return 0;
}
