#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int,int>>> g(n);
    for (int i = 0; i < m; i++) {
        int s, d, l;
        cin >> s >> d >> l;
        g[s].push_back({d, l});
    }
    int full = 1 << n;
    vector<vector<int>> dp(full, vector<int>(n, -1));
    dp[1][0] = 0;
    int ans = -1;
    for (int mask = 1; mask < full; mask++) {
        for (int v = 0; v < n; v++) {
            if (dp[mask][v] < 0) continue;
            if (v == n - 1) ans = max(ans, dp[mask][v]);
            for (auto &e : g[v]) {
                int u = e.first, w = e.second;
                if (mask >> u & 1) continue;
                int nm = mask | (1 << u);
                dp[nm][u] = max(dp[nm][u], dp[mask][v] + w);
            }
        }
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(2^n n^2), Memory: O(2^n n)
