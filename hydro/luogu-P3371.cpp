#include <bits/stdc++.h>
using namespace std;

// Unreachable sentinel: 2^31 - 1, matching the required output value.
static const long long INF = 2147483647LL;

int main() {
    int n, m, s;
    if (scanf("%d %d %d", &n, &m, &s) != 3) return 0;

    vector<vector<pair<int, int> > > g(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        // Directed edge u -> v with length w; multiple edges are allowed.
        g[u].push_back(make_pair(v, w));
    }

    // Dijkstra with a min-heap on 64-bit distances.
    vector<long long> dist(n + 1, INF);
    dist[s] = 0;

    typedef pair<long long, int> Node;  // (distance, vertex)
    priority_queue<Node, vector<Node>, greater<Node> > pq;
    pq.push(make_pair(0LL, s));

    while (!pq.empty()) {
        Node cur = pq.top();
        pq.pop();
        long long d = cur.first;
        int u = cur.second;
        if (d != dist[u]) continue;  // stale entry, skip it

        for (size_t i = 0; i < g[u].size(); ++i) {
            int v = g[u][i].first;
            int w = g[u][i].second;
            long long nd = d + (long long)w;
            if (nd < dist[v]) {
                dist[v] = nd;
                pq.push(make_pair(nd, v));
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (i > 1) putchar(' ');
        printf("%lld", dist[i]);
    }
    putchar('\n');

    return 0;
}
