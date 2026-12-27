#include <bits/stdc++.h>
using namespace std;

// DP[i][j]: max facade using first i lots, with j buildings
// For each end position i, try all possible start positions s in [i-t+1, i]
// For each, get min height in [s, i], and update DP[i][j] = max(DP[s-1][j-1] + min_height*(i-s+1))

int main() {
    int n, k, t;
    cin >> n >> k >> t;
    vector<int> r(n+1);
    for (int i = 1; i <= n; ++i) cin >> r[i];

    // Precompute RMQ for min queries
    vector<vector<int>> st(n+1, vector<int>(10));
    for (int i = 1; i <= n; ++i) st[i][0] = r[i];
    for (int j = 1; (1<<j) <= n; ++j) {
        for (int i = 1; i + (1<<j) - 1 <= n; ++i) {
            st[i][j] = min(st[i][j-1], st[i + (1<<(j-1))][j-1]);
        }
    }
    auto get_min = [&](int l, int r) {
        int len = r - l + 1;
        int j = 31 - __builtin_clz(len);
        return min(st[l][j], st[r - (1<<j) + 1][j]);
    };

    // DP
    vector<vector<int>> dp(n+1, vector<int>(k+1, 0));
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j <= k; ++j) {
            dp[i][j] = dp[i-1][j]; // not using i-th lot
        }
        for (int j = 1; j <= k; ++j) {
            for (int len = 1; len <= t && i-len+1 >= 1; ++len) {
                int s = i - len + 1;
                int min_h = get_min(s, i);
                dp[i][j] = max(dp[i][j], dp[s-1][j-1] + min_h * len);
            }
        }
    }
    int ans = 0;
    for (int j = 0; j <= k; ++j) ans = max(ans, dp[n][j]);
    cout << ans << endl;
    return 0;
}
