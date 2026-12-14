#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, s, t;
    long long g, q;
    cin >> n >> m >> s >> t >> g >> q;
    vector<long long> h(n + 1), l(n + 1);
    for (int i = 1; i <= n; i++) cin >> h[i] >> l[i];
    vector<vector<pair<int,long long>>> gph(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v; long long w;
        cin >> u >> v >> w;
        gph[u].push_back(make_pair(v, w));
        gph[v].push_back(make_pair(u, w));
    }
    const long long INF = LLONG_MAX / 4;
    vector<long long> dist(n + 1, INF);
    dist[s] = 0;
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
    pq.push(make_pair(0, s));
    while (!pq.empty()) {
        long long d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d != dist[u]) continue;
        for (size_t i = 0; i < gph[u].size(); i++) {
            int v = gph[u][i].first;
            long long w = gph[u][i].second;
            long long nd = d + w;
            if (v != t && v != s) {
                if (h[v] + q * nd > l[v]) continue;
            }
            if (nd < dist[v]) {
                dist[v] = nd;
                pq.push(make_pair(nd, v));
            }
        }
    }
    if (dist[t] <= g) cout << dist[t] << "\n";
    else cout << "wtnap wa kotori no oyatsu desu!\n";
    return 0;
}
// Time: O((n + m) log n), Memory: O(n + m)
