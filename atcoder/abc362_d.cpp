#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    scanf("%d %d", &N, &M);
    vector<long long> A(N + 1);
    for (int i = 1; i <= N; i++) {
        scanf("%lld", &A[i]);
    }
    vector<vector<pair<int, long long>>> adj(N + 1);
    for (int j = 0; j < M; j++) {
        int u, v;
        long long b;
        scanf("%d %d %lld", &u, &v, &b);
        adj[u].push_back({v, b});
        adj[v].push_back({u, b});
    }
    const long long INF = (1LL << 62);
    vector<long long> dist(N + 1, INF);
    dist[1] = A[1];
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    pq.push({dist[1], 1});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (auto &e : adj[u]) {
            int v = e.first;
            long long w = e.second;
            long long nd = d + w + A[v];
            if (nd < dist[v]) {
                dist[v] = nd;
                pq.push({nd, v});
            }
        }
    }
    for (int i = 2; i <= N; i++) {
        printf("%lld%c", dist[i], i == N ? '\n' : ' ');
    }
    return 0;
}
