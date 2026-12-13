#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> c(n + 1), w(n + 1);
    for (int i = 1; i <= n; ++i) cin >> c[i];
    for (int i = 1; i <= n; ++i) cin >> w[i];
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v; cin >> u >> v;
        g[u].push_back(v);
    }
    vector<long long> sum(n + 1, 0);
    vector<int> vis(n + 1, 0);
    int ans = 0;
    for (int s = 1; s <= n; ++s) {
        if (c[s] != 1) continue;
        for (int k = 2; k <= n; ++k) sum[k] = 0;
        vector<int> stk; stk.push_back(s);
        vis[s] = s;
        while (!stk.empty()) {
            int u = stk.back(); stk.pop_back();
            if (c[u] >= 2) sum[c[u]] += w[u];
            for (int v : g[u]) {
                if (vis[v] != s) { vis[v] = s; stk.push_back(v); }
            }
        }
        for (int k = 2; k <= n; ++k) {
            if (w[s] > 0) ans = max(ans, (int)(sum[k] / w[s]));
        }
    }
    cout << ans << '\n';
    return 0;
}
// Time: O(n(n+m)), Memory: O(n+m)
