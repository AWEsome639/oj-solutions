#include <bits/stdc++.h>
using namespace std;

/*
 * Problem 6103 (P2053): M workers, N cars, all cars arrive at time 0.
 * If one worker repairs cars c1, c2, ..., ck in that order, the sum of all
 * completion times is t(c1) + (t(c1)+t(c2)) + ... = sum over p (p counted
 * from the last one) of p * t(c_p). So a car matched to "the k-th last job of
 * worker j" contributes k * T[i][j] to the total waiting time.
 * This is an assignment problem -> min cost max flow with unit capacities.
 * Answer = total waiting time / N.
 */

struct Edge {
    int to, next, cap, cost;
};

static void addEdge(vector<Edge> &es, vector<int> &head, int u, int v, int cap, int cost) {
    es.push_back(Edge{v, head[u], cap, cost});
    head[u] = (int)es.size() - 1;
    es.push_back(Edge{u, head[v], 0, -cost});
    head[v] = (int)es.size() - 1;
}

int main() {
    int M, N;
    if (scanf("%d %d", &M, &N) != 2) return 0;
    vector<vector<int> > t(N + 1, vector<int>(M + 1, 0));
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= M; j++) scanf("%d", &t[i][j]);

    int S = 0;
    int carBase = 1;                 /* nodes 1..N : cars */
    int slotBase = 1 + N;            /* slot nodes: (worker, position from end) */
    int sink = slotBase + M * N;
    int V = sink + 1;

    vector<int> head(V, -1);
    vector<Edge> es;
    es.reserve(2 * (N + N * M * N + M * N) + 10);

    for (int i = 1; i <= N; i++) addEdge(es, head, S, carBase + i - 1, 1, 0);
    for (int j = 1; j <= M; j++)
        for (int k = 1; k <= N; k++)
            addEdge(es, head, slotBase + (j - 1) * N + (k - 1), sink, 1, 0);

    for (int i = 1; i <= N; i++) {
        int cu = carBase + i - 1;
        for (int j = 1; j <= M; j++) {
            for (int k = 1; k <= N; k++) {
                int id = slotBase + (j - 1) * N + (k - 1);
                addEdge(es, head, cu, id, 1, k * t[i][j]);
            }
        }
    }

    long long totalCost = 0;
    vector<long long> dist(V);
    vector<int> prevE(V);
    vector<char> inq(V, 0);
    const long long INFLL = (long long)4e18;

    while (true) {
        for (int i = 0; i < V; i++) dist[i] = INFLL;
        for (int i = 0; i < V; i++) inq[i] = 0;
        dist[S] = 0;
        deque<int> q;
        q.push_back(S);
        inq[S] = 1;
        while (!q.empty()) {                     /* SPFA with small label first */
            int u = q.front();
            q.pop_front();
            inq[u] = 0;
            for (int e = head[u]; e != -1; e = es[e].next) {
                if (es[e].cap <= 0) continue;
                int v = es[e].to;
                long long nd = dist[u] + es[e].cost;
                if (nd < dist[v]) {
                    dist[v] = nd;
                    prevE[v] = e;
                    if (!inq[v]) {
                        inq[v] = 1;
                        if (!q.empty() && dist[v] < dist[q.front()]) q.push_front(v);
                        else q.push_back(v);
                    }
                }
            }
        }
        if (dist[sink] >= INFLL) break;

        int f = INT_MAX;                         /* bottleneck, keep it general */
        for (int v = sink; v != S; ) {
            int e = prevE[v];
            if (es[e].cap < f) f = es[e].cap;
            v = es[e ^ 1].to;
        }
        for (int v = sink; v != S; ) {
            int e = prevE[v];
            es[e].cap -= f;
            es[e ^ 1].cap += f;
            v = es[e ^ 1].to;
        }
        totalCost += dist[sink] * f;
    }

    printf("%.2f\n", (double)totalCost / (double)N);
    return 0;
}
