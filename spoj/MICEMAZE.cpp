#include <bits/stdc++.h>
using namespace std;

// MICEMAZE: count cells that can reach the exit within T time units.
// Run Dijkstra on the reversed graph starting from the exit cell.
int main() {
    int N, E, T, M;
    if (!(cin >> N)) return 0;
    cin >> E >> T >> M;

    // Reverse adjacency list: rev[b] holds (a, w) for original edge a -> b.
    vector<vector<pair<int, int> > > rev(N + 1);
    for (int i = 0; i < M; ++i) {
        int a, b, w;
        cin >> a >> b >> w;
        rev[b].push_back(make_pair(a, w));
    }

    const int INF = 1000000000;
    vector<int> dist(N + 1, INF);

    // Min-heap of (distance, node).
    priority_queue<pair<int, int>, vector<pair<int, int> >, greater<pair<int, int> > > pq;

    dist[E] = 0;
    pq.push(make_pair(0, E));

    while (!pq.empty()) {
        pair<int, int> top = pq.top();
        pq.pop();
        int d = top.first;
        int u = top.second;
        if (d > dist[u]) continue;          // stale entry
        for (size_t i = 0; i < rev[u].size(); ++i) {
            int v = rev[u][i].first;
            int w = rev[u][i].second;
            if (dist[v] > d + w) {
                dist[v] = d + w;
                pq.push(make_pair(dist[v], v));
            }
        }
    }

    int mice = 0;
    for (int i = 1; i <= N; ++i) {
        if (dist[i] <= T) ++mice;
    }

    cout << mice << "\n";
    return 0;
}
