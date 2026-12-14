#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    int N = 2 * n;
    vector<vector<int>> g(N);
    vector<int> indeg(N, 0);
    auto addEdge = [&](int u, int v) { g[u].push_back(v); indeg[v]++; };

    for (int i = 1; i <= n; i++) addEdge(2 * (i - 1), 2 * (i - 1) + 1);

    vector<vector<int> > rg(N);   // reverse edges, for the backwards Kahn pass
    for (int e = 0; e < m; e++) {
        int t, x, y;
        scanf("%d %d %d", &t, &x, &y);
        int ax = 2 * (x - 1), bx = ax + 1;
        int ay = 2 * (y - 1), by = ay + 1;
        if (t == 1) {
            addEdge(ax, by);
            addEdge(ay, bx);
        } else {
            addEdge(bx, ay);
        }
    }

    // The goal is the lexicographically smallest (a1,b1,a2,b2,...), i.e. the
    // lexicographically smallest vector of positions of nodes 0,1,2,...
    // That is obtained by building the order from the BACK with a max-heap
    // (min-heap forward Kahn optimises the wrong direction).
    {
        vector<int> outdeg(N, 0);
        for (int u = 0; u < N; u++)
            for (size_t k = 0; k < g[u].size(); k++) { outdeg[u]++; rg[g[u][k]].push_back(u); }
        priority_queue<int> pq;
        for (int i = 0; i < N; i++) if (outdeg[i] == 0) pq.push(i);
        vector<int> order;
        order.reserve(N);
        vector<int> pos(N, 0);
        while (!pq.empty()) {
            int u = pq.top(); pq.pop();
            order.push_back(u);
            for (size_t k = 0; k < rg[u].size(); k++) {
                int w2 = rg[u][k];
                if (--outdeg[w2] == 0) pq.push(w2);
            }
        }
        if ((int)order.size() != N) {
            printf("Wrong\n");
            return 0;
        }
        // order[k] is the node that must be placed last-but-k; position = N-k
        vector<int> rank2(N);
        for (int k = 0; k < N; k++) rank2[order[k]] = N - k;
        for (int i = 1; i <= n; i++) printf("%d %d\n", rank2[2 * (i - 1)], rank2[2 * (i - 1) + 1]);
        return 0;
    }

}
