#include <bits/stdc++.h>
using namespace std;

// Johnson's algorithm: Bellman-Ford for potentials + n Dijkstra runs
static const long long BIG = 1000000000LL;
static const long long INF = (long long)4e18;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    vector<int> eu(m), ev(m);
    vector<long long> ew(m);
    for (int i = 0; i < m; i++) {
        int u, v;
        long long w;
        scanf("%d %d %lld", &u, &v, &w);
        eu[i] = u - 1;
        ev[i] = v - 1;
        ew[i] = w;
    }

    // Initial potentials: super source with 0-weight edges to every node
    vector<long long> h(n, 0);
    bool negCycle = false;
    for (int it = 0; it < n; it++) {
        bool updated = false;
        for (int i = 0; i < m; i++) {
            int u = eu[i], v = ev[i];
            long long w = ew[i];
            if (h[u] + w < h[v]) {
                h[v] = h[u] + w;
                updated = true;
            }
        }
        if (!updated) break;
        if (it == n - 1) negCycle = true;
    }
    if (negCycle) {
        printf("-1\n");
        return 0;
    }

    // Reweight edges so that all edge weights become non-negative
    vector<vector<pair<int, long long> > > g(n);
    for (int i = 0; i < m; i++) {
        int u = eu[i], v = ev[i];
        long long w = ew[i] + h[u] - h[v];
        g[u].push_back(make_pair(v, w));
    }

    for (int s = 0; s < n; s++) {
        vector<long long> d(n, INF);
        vector<char> done(n, 0);
        typedef pair<long long, int> Node;
        priority_queue<Node, vector<Node>, greater<Node> > pq;
        d[s] = 0;
        pq.push(make_pair(0LL, s));
        while (!pq.empty()) {
            Node cur = pq.top();
            pq.pop();
            int u = cur.second;
            if (done[u]) continue;
            done[u] = 1;
            for (size_t k = 0; k < g[u].size(); k++) {
                int v = g[u][k].first;
                long long w = g[u][k].second;
                if (d[u] + w < d[v]) {
                    d[v] = d[u] + w;
                    pq.push(make_pair(d[v], v));
                }
            }
        }

        long long ans = 0;
        for (int j = 0; j < n; j++) {
            long long disj;
            if (j == s) {
                disj = 0;
            } else if (d[j] == INF) {
                disj = BIG;
            } else {
                disj = d[j] + h[j] - h[s];
            }
            ans += (long long)(j + 1) * disj;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
