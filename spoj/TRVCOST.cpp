#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    const int V = 501;
    vector<vector<pair<int,int>>> adj(V);
    for (int i = 0; i < N; ++i) {
        int a, b, w;
        scanf("%d %d %d", &a, &b, &w);
        if (a >= 0 && a < V && b >= 0 && b < V) {
            adj[a].push_back({b, w});
            adj[b].push_back({a, w});
        }
    }
    int U, Q;
    scanf("%d %d", &U, &Q);
    const int INF = 1e9;
    vector<int> dist(V, INF);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    if (U >= 0 && U < V) { dist[U] = 0; pq.push({0, U}); }
    while (!pq.empty()) {
        auto cur = pq.top(); pq.pop();
        int d = cur.first, u = cur.second;
        if (d != dist[u]) continue;
        for (auto &e : adj[u]) {
            int v = e.first, w = e.second;
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }
    string out;
    while (Q--) {
        int dest;
        scanf("%d", &dest);
        if (dest < 0 || dest >= V || dist[dest] >= INF / 2) out += "NO PATH\n";
        else {
            out += to_string(dist[dest]);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
