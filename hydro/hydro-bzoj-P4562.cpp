#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> adj(n + 1);
    vector<int> indeg(n + 1, 0), outdeg(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        if (a < 1 || a > n || b < 1 || b > n) continue;
        adj[a].push_back(b);
        indeg[b]++;
        outdeg[a]++;
    }
    vector<int> origIndeg = indeg;
    vector<long long> dp(n + 1, 0);
    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (indeg[i] == 0) {
            dp[i] = 1;
            q.push(i);
        }
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            dp[v] += dp[u];
            if (--indeg[v] == 0) q.push(v);
        }
    }
    long long ans = 0;
    for (int i = 1; i <= n; i++) {
        if (outdeg[i] == 0 && origIndeg[i] > 0) ans += dp[i];
        // isolated species (origIndeg==0 && outdeg==0) not counted
    }
    cout << ans << "\n";
    return 0;
}
