#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    // dp[i][j] = the single value segment [i, j] collapses into,
    // or 0 when that segment cannot be merged into one number at all.
    vector<vector<int>> dp(n + 2, vector<int>(n + 2, 0));

    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        dp[i][i] = a[i];
        ans = max(ans, a[i]);
    }

    // Merging two equal x into x + 1 keeps sum(2^value) unchanged, so a
    // fully mergeable segment has exactly one possible result value.
    for (int len = 2; len <= n; ++len) {
        for (int i = 1; i + len - 1 <= n; ++i) {
            int j = i + len - 1;
            for (int k = i; k < j; ++k) {
                if (dp[i][k] != 0 && dp[i][k] == dp[k + 1][j]) {
                    dp[i][j] = dp[i][k] + 1;
                    break;
                }
            }
            ans = max(ans, dp[i][j]);
        }
    }

    cout << ans << "\n";
    return 0;
}
