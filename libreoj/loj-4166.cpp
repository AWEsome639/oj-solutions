#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    vector<long long> f(N + 1);
    for (int i = 1; i <= N; ++i) cin >> f[i];
    vector<vector<pair<int, long long>>> g(N + 1);
    for (int i = 0; i < M; ++i) {
        int a, b; long long c;
        cin >> a >> b >> c;
        g[a].push_back(make_pair(b, c));
        g[b].push_back(make_pair(a, c));
    }
    priority_queue<pair<long long, int> > pq;
    for (int i = 1; i <= N; ++i) pq.push(make_pair(f[i], i));
    while (!pq.empty()) {
        pair<long long, int> top = pq.top(); pq.pop();
        long long val = top.first; int u = top.second;
        if (val != f[u]) continue;
        for (size_t e = 0; e < g[u].size(); ++e) {
            int v = g[u][e].first;
            long long c = g[u][e].second;
            if (f[u] - c > f[v]) {
                f[v] = f[u] - c;
                pq.push(make_pair(f[v], v));
            }
        }
    }
    for (int i = 1; i <= N; ++i) cout << f[i] << '\n';
    return 0;
}
// Time: O((N+M) log N), Memory: O(N+M)
