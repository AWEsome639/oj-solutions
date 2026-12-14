#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n, k, m;
vector<vector<pair<int,ll>>> adj;
vector<vector<ll>> dp;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k >> m;
    vector<int> term(k);
    for (int i = 0; i < k; ++i) cin >> term[i];
    adj.assign(n + 1, {});
    for (int i = 0; i < m; ++i) {
        int u, v; ll c;
        cin >> u >> v >> c;
        adj[u].push_back(make_pair(v, c));
        adj[v].push_back(make_pair(u, c));
    }
    int full = 1 << k;
    dp.assign(full, vector<ll>(n + 1, LLONG_MAX));
    for (int i = 0; i < k; ++i) dp[1 << i][term[i]] = 0;
    for (int mask = 1; mask < full; ++mask) {
        // subset merge
        for (int sub = (mask - 1) & mask; sub; sub = (sub - 1) & mask) {
            int other = mask ^ sub;
            if (sub > other) continue;
            for (int v = 1; v <= n; ++v) {
                if (dp[sub][v] != LLONG_MAX && dp[other][v] != LLONG_MAX) {
                    dp[mask][v] = min(dp[mask][v], dp[sub][v] + dp[other][v]);
                }
            }
        }
        // Dijkstra relaxation
        priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
        for (int v = 1; v <= n; ++v) {
            if (dp[mask][v] != LLONG_MAX) pq.push(make_pair(dp[mask][v], v));
        }
        while (!pq.empty()) {
            pair<ll,int> top = pq.top(); pq.pop();
            ll d = top.first; int u = top.second;
            if (d != dp[mask][u]) continue;
            for (size_t i = 0; i < adj[u].size(); ++i) {
                int v = adj[u][i].first; ll w = adj[u][i].second;
                if (dp[mask][v] > d + w) {
                    dp[mask][v] = d + w;
                    pq.push(make_pair(dp[mask][v], v));
                }
            }
        }
    }
    ll ans = LLONG_MAX;
    for (int v = 1; v <= n; ++v) ans = min(ans, dp[full - 1][v]);
    cout << ans << "\n";
    return 0;
}
// Time: O(3^k n + 2^k (m log n)), Memory: O(2^k n)
