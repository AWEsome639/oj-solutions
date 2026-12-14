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

    priority_queue<int, vector<int>, greater<int>> pq;
    for (int i = 0; i < N; i++) if (indeg[i] == 0) pq.push(i);

    vector<int> order;
    order.reserve(N);
    while (!pq.empty()) {
        int u = pq.top(); pq.pop();
        order.push_back(u);
        for (int v : g[u]) {
            if (--indeg[v] == 0) pq.push(v);
        }
    }

    if ((int)order.size() != N) {
        printf("Wrong\n");
        return 0;
    }

    vector<int> rank(N);
    for (int i = 0; i < N; i++) rank[order[i]] = i + 1;
    for (int i = 1; i <= n; i++) {
        printf("%d %d\n", rank[2 * (i - 1)], rank[2 * (i - 1) + 1]);
    }
    return 0;
}
// Time: O((n+m) log n), Memory: O(n+m)
