#include <bits/stdc++.h>

using namespace std;

// Large enough sentinel for unreachable vertices
const long long INF = (long long)4e18;

int main() {
    // Fast input and output
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s;
    if (!(cin >> n >> m >> s)) return 0;

    // Adjacency list stored as (target, weight) pairs
    vector<vector<pair<int, long long> > > graph(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        graph[u].push_back(make_pair(v, w));
    }

    // Dijkstra with a min-heap and lazy deletion
    vector<long long> dist(n + 1, INF);
    priority_queue<pair<long long, int>,
                   vector<pair<long long, int> >,
                   greater<pair<long long, int> > > pq;

    dist[s] = 0;
    pq.push(make_pair(0LL, s));

    while (!pq.empty()) {
        pair<long long, int> top = pq.top();
        pq.pop();

        long long d = top.first;
        int u = top.second;

        // Ignore entries that were already improved
        if (d != dist[u]) continue;

        for (size_t i = 0; i < graph[u].size(); ++i) {
            int v = graph[u][i].first;
            long long w = graph[u][i].second;
            long long nd = d + w;
            if (nd < dist[v]) {
                dist[v] = nd;
                pq.push(make_pair(nd, v));
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (i > 1) cout << ' ';
        cout << dist[i];
    }
    cout << '\n';

    return 0;
}
