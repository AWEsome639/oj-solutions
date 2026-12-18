#include <bits/stdc++.h>
using namespace std;

/*
 * Problem: NOI2008 Volunteer Recruitment (P3980)
 * Model: min-cost max-flow on the difference graph.
 * Let a[0] = a[n+1] = 0 and d[i] = a[i] - a[i-1] for i = 1..n+1.
 *   d[i] > 0 : edge S -> i with capacity d[i], cost 0
 *   d[i] < 0 : edge i -> T with capacity -d[i], cost 0
 *   each day i : edge (i+1) -> i with capacity BIG, cost 0
 *   volunteer (s,t,c) : edge s -> (t+1) with capacity BIG, cost c
 * The min cost of the max flow equals the minimum total salary.
 */

static const long long INFLL = (long long)1e18;

struct MCMF {
    struct Edge {
        int to;
        int nxt;
        long long cap;
        long long cost;
    };

    int n;
    vector<Edge> e;
    vector<int> head;

    explicit MCMF(int nodeCount) : n(nodeCount), head(nodeCount, -1) {
        e.reserve(nodeCount * 8);
    }

    void addEdge(int u, int v, long long cap, long long cost) {
        e.push_back(Edge{v, head[u], cap, cost});
        head[u] = (int)e.size() - 1;
        e.push_back(Edge{u, head[v], 0, -cost});
        head[v] = (int)e.size() - 1;
    }

    long long minCostMaxFlow(int s, int t) {
        long long totalCost = 0;
        vector<long long> dist(n, INFLL);
        vector<int> pre(n, -1);
        vector<char> inq(n, 0);

        while (true) {
            fill(dist.begin(), dist.end(), INFLL);
            fill(inq.begin(), inq.end(), 0);
            fill(pre.begin(), pre.end(), -1);

            deque<int> q;
            dist[s] = 0;
            inq[s] = 1;
            q.push_back(s);

            while (!q.empty()) {
                int u = q.front();
                q.pop_front();
                inq[u] = 0;
                for (int id = head[u]; id != -1; id = e[id].nxt) {
                    if (e[id].cap <= 0) continue;
                    int v = e[id].to;
                    long long nd = dist[u] + e[id].cost;
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        pre[v] = id;
                        if (!inq[v]) {
                            inq[v] = 1;
                            if (!q.empty() && nd < dist[q.front()]) q.push_front(v);
                            else q.push_back(v);
                        }
                    }
                }
            }

            if (dist[t] >= INFLL) break;

            long long push = INFLL;
            for (int v = t; v != s; v = e[pre[v] ^ 1].to) {
                if (e[pre[v]].cap < push) push = e[pre[v]].cap;
            }
            for (int v = t; v != s; v = e[pre[v] ^ 1].to) {
                e[pre[v]].cap -= push;
                e[pre[v] ^ 1].cap += push;
            }
            totalCost += push * dist[t];
        }
        return totalCost;
    }
};

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    /* a[0] and a[n+1] stay 0 by initialization */
    vector<long long> a(n + 2, 0);
    for (int i = 1; i <= n; ++i) {
        long long x;
        if (scanf("%lld", &x) != 1) return 0;
        a[i] = x;
    }

    const int S = 0;
    const int T = n + 2;
    MCMF mf(n + 3);
    const long long BIG = (long long)1e15;

    for (int i = 1; i <= n + 1; ++i) {
        long long d = a[i] - a[i - 1];
        if (d > 0) mf.addEdge(S, i, d, 0);
        else if (d < 0) mf.addEdge(i, T, -d, 0);
    }

    for (int i = 1; i <= n; ++i) {
        mf.addEdge(i + 1, i, BIG, 0);
    }

    for (int j = 0; j < m; ++j) {
        int s, t;
        long long c;
        if (scanf("%d %d %lld", &s, &t, &c) != 3) return 0;
        mf.addEdge(s, t + 1, BIG, c);
    }

    printf("%lld\n", mf.minCostMaxFlow(S, T));
    return 0;
}
