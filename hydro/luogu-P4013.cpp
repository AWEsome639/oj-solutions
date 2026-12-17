#include <bits/stdc++.h>
using namespace std;

const int INF = 1000000000;

struct Edge {
    int to, cap, cost, rev;
};

// Min cost max flow with SPFA shortest path augmentation.
// All original edges go forward along a DAG, so the initial residual graph
// has no negative cycle and successive shortest paths stay optimal.
struct MCMF {
    int N;
    vector<vector<Edge>> g;
    MCMF(int n) : N(n), g(n) {}
    void add(int u, int v, int cap, int cost) {
        g[u].push_back({v, cap, cost, (int)g[v].size()});
        g[v].push_back({u, 0, -cost, (int)g[u].size() - 1});
    }
    int solve(int s, int t, int need) {
        int flow = 0, cost = 0;
        vector<int> dist(N), pv(N), pe(N);
        vector<char> inq(N);
        while (flow < need) {
            for (int i = 0; i < N; i++) {
                dist[i] = INF;
                pv[i] = -1;
                inq[i] = 0;
            }
            deque<int> q;
            dist[s] = 0;
            q.push_back(s);
            inq[s] = 1;
            while (!q.empty()) {
                int u = q.front();
                q.pop_front();
                inq[u] = 0;
                for (int i = 0; i < (int)g[u].size(); i++) {
                    const Edge &e = g[u][i];
                    if (e.cap > 0 && dist[u] + e.cost < dist[e.to]) {
                        dist[e.to] = dist[u] + e.cost;
                        pv[e.to] = u;
                        pe[e.to] = i;
                        if (!inq[e.to]) {
                            inq[e.to] = 1;
                            if (!q.empty() && dist[e.to] < dist[q.front()])
                                q.push_front(e.to);
                            else
                                q.push_back(e.to);
                        }
                    }
                }
            }
            if (dist[t] >= INF) break;
            int f = need - flow;
            for (int v = t; v != s; v = pv[v]) f = min(f, g[pv[v]][pe[v]].cap);
            for (int v = t; v != s; v = pv[v]) {
                Edge &e = g[pv[v]][pe[v]];
                e.cap -= f;
                g[v][e.rev].cap += f;
            }
            flow += f;
            cost += f * dist[t];
        }
        return cost;
    }
};

int main() {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 0;

    vector<vector<int>> a(n + 1), inId(n + 1), outId(n + 1);
    int nodes = 0;
    for (int i = 1; i <= n; i++) {
        int cnt = m + i - 1;
        a[i].assign(cnt + 1, 0);
        inId[i].assign(cnt + 1, 0);
        outId[i].assign(cnt + 1, 0);
        for (int j = 1; j <= cnt; j++) {
            if (scanf("%d", &a[i][j]) != 1) return 0;
            inId[i][j] = nodes++;
            outId[i][j] = nodes++;
        }
    }

    // nodeCap: capacity of the split edge of a digit (its value edge)
    // edgeCap: capacity of a move edge between two digits
    // sinkCap: capacity from a bottom digit to the sink
    int cfg[3][3] = {
        {1, 1, 1},          // rule 1: nothing may be shared
        {INF, 1, INF},      // rule 2: only digit nodes may be shared
        {INF, INF, INF}     // rule 3: everything may be shared
    };

    for (int q = 0; q < 3; q++) {
        int nodeCap = cfg[q][0], edgeCap = cfg[q][1], sinkCap = cfg[q][2];
        int S = nodes, T = nodes + 1;
        MCMF mf(nodes + 2);

        for (int i = 1; i <= n; i++) {
            int cnt = m + i - 1;
            for (int j = 1; j <= cnt; j++) {
                // Negative cost so that min cost becomes max total sum.
                mf.add(inId[i][j], outId[i][j], nodeCap, -a[i][j]);
            }
        }
        for (int i = 1; i < n; i++) {
            int cnt = m + i - 1;
            for (int j = 1; j <= cnt; j++) {
                // Down-left and down-right moves.
                mf.add(outId[i][j], inId[i + 1][j], edgeCap, 0);
                mf.add(outId[i][j], inId[i + 1][j + 1], edgeCap, 0);
            }
        }
        for (int j = 1; j <= m; j++) mf.add(S, inId[1][j], 1, 0);
        int last = m + n - 1;
        for (int j = 1; j <= last; j++) mf.add(outId[n][j], T, sinkCap, 0);

        int cost = mf.solve(S, T, m);
        printf("%d\n", -cost);
    }
    return 0;
}
