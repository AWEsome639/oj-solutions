#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to, rev, cap;
    long long cost;
};

class MinCostMaxFlow {
public:
    int n;
    vector<vector<Edge>> g;
    vector<long long> dist;
    vector<int> pv, pe, inq;

    MinCostMaxFlow(int n) : n(n), g(n), dist(n), pv(n), pe(n), inq(n) {}

    void add_edge(int from, int to, int cap, long long cost) {
        g[from].push_back({to, (int)g[to].size(), cap, cost});
        g[to].push_back({from, (int)g[from].size() - 1, 0, -cost});
    }

    long long min_cost_flow(int s, int t, int maxf) {
        long long res = 0;
        int flow = 0;
        while (flow < maxf) {
            fill(dist.begin(), dist.end(), LLONG_MAX);
            fill(inq.begin(), inq.end(), 0);
            dist[s] = 0;
            queue<int> q;
            q.push(s);
            inq[s] = 1;
            while (!q.empty()) {
                int v = q.front(); q.pop();
                inq[v] = 0;
                for (int i = 0; i < (int)g[v].size(); ++i) {
                    Edge &e = g[v][i];
                    if (e.cap > 0 && dist[e.to] > dist[v] + e.cost) {
                        dist[e.to] = dist[v] + e.cost;
                        pv[e.to] = v;
                        pe[e.to] = i;
                        if (!inq[e.to]) {
                            q.push(e.to);
                            inq[e.to] = 1;
                        }
                    }
                }
            }
            if (dist[t] == LLONG_MAX) break;
            int add = maxf - flow;
            for (int v = t; v != s; v = pv[v]) {
                add = min(add, g[pv[v]][pe[v]].cap);
            }
            flow += add;
            res += add * dist[t];
            for (int v = t; v != s; v = pv[v]) {
                Edge &e = g[pv[v]][pe[v]];
                e.cap -= add;
                g[v][e.rev].cap += add;
            }
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K, T;
    cin >> N >> M >> K >> T;

    vector<vector<int>> t(N, vector<int>(N));
    vector<vector<int>> f(N, vector<int>(N));

    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            cin >> t[i][j];

    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            cin >> f[i][j];

    struct Req {
        int a, b, s, tt, c;
    };
    vector<Req> req(M);
    for (int i = 0; i < M; ++i) {
        cin >> req[i].a >> req[i].b >> req[i].s >> req[i].tt >> req[i].c;
    }

    // Floyd-Warshall for min time and min cost between airports
    vector<vector<int>> distT(N, vector<int>(N));
    vector<vector<int>> distF(N, vector<int>(N));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            distT[i][j] = t[i][j];
            distF[i][j] = f[i][j];
        }
    }
    for (int k = 0; k < N; ++k) {
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                if (distT[i][j] > distT[i][k] + distT[k][j]) {
                    distT[i][j] = distT[i][k] + distT[k][j];
                    distF[i][j] = distF[i][k] + distF[k][j];
                }
            }
        }
    }

    // Build graph for min-cost max-flow
    // Nodes: 0 = source, 1 = sink, 2..2+M-1 = request nodes (in), 2+M..2+2M-1 = request nodes (out)
    // Additional nodes for "aircraft flow" between requests? Actually we use standard technique:
    // Each request is a node with capacity 1 and cost -c (profit).
    // Edges from source to request if can start from base, from request to sink if can return to base.
    // Edge from request i to request j if can do i then j.
    // Then we need to send K units of flow (aircrafts) from source to sink, maximizing profit.
    // Since we want max profit, we use negative costs and take min cost, then negate.

    int S = 0;
    int Tnode = 1;
    int base = 2;
    int total_nodes = 2 + 2 * M;
    MinCostMaxFlow mcmf(total_nodes);

    long long total_profit = 0;

    for (int i = 0; i < M; ++i) {
        int in = base + i;
        int out = base + M + i;
        // capacity 1, cost -c
        mcmf.add_edge(in, out, 1, -req[i].c);
        total_profit += req[i].c;

        // from source to in if can start from base 0 at time 0
        // Need: distT[0][req[i].a] <= req[i].s
        if (distT[0][req[i].a] <= req[i].s) {
            mcmf.add_edge(S, in, 1, distF[0][req[i].a]);
        }

        // from out to sink if can return to base 0 by time T
        // Need: req[i].tt + distT[req[i].b][0] <= T
        if (req[i].tt + distT[req[i].b][0] <= T) {
            mcmf.add_edge(out, Tnode, 1, distF[req[i].b][0]);
        }
    }

    // Edges between requests: i -> j if can do i then j
    for (int i = 0; i < M; ++i) {
        int out_i = base + M + i;
        for (int j = 0; j < M; ++j) {
            if (i == j) continue;
            // Need: req[i].tt + distT[req[i].b][req[j].a] <= req[j].s
            if (req[i].tt + distT[req[i].b][req[j].a] <= req[j].s) {
                int in_j = base + j;
                mcmf.add_edge(out_i, in_j, 1, distF[req[i].b][req[j].a]);
            }
        }
    }

    // Send K units of flow
    long long min_cost = mcmf.min_cost_flow(S, Tnode, K);

    // The min_cost includes costs of empty flights (positive) and negative profits.
    // Actually we added -c for each request, so min_cost = sum(empty costs) - sum(profits of chosen requests)
    // We want max profit = sum(profits) - sum(empty costs) = -min_cost
    long long answer = -min_cost;
    cout << answer << "\n";

    return 0;
}
