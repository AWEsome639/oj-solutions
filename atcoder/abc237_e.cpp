#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, M; scanf("%d %d", &N, &M);
    vector<long long> H(N);
    for (auto &h : H) scanf("%lld", &h);
    vector<vector<int>> g(N);
    for (int i = 0; i < M; i++) { int u, v; scanf("%d %d", &u, &v); --u; --v; g[u].push_back(v); g[v].push_back(u); }
    const long long INF = LLONG_MAX / 4;
    vector<long long> dist(N, INF);
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq;
    dist[0] = 0; pq.push({0, 0});
    while (!pq.empty()) {
        auto [d, v] = pq.top(); pq.pop();
        if (d > dist[v]) continue;
        for (int u : g[v]) {
            long long w = H[u] > H[v] ? (H[u] - H[v]) : 0;
            if (d + w < dist[u]) { dist[u] = d + w; pq.push({d + w, u}); }
        }
    }
    long long ans = 0;
    for (int v = 0; v < N; v++) ans = max(ans, H[0] - H[v] - dist[v]);
    printf("%lld\n", ans);
    return 0;
}
