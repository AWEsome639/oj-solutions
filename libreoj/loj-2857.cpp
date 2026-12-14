#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    long long m;
    cin >> n >> m;
    vector<long long> x(n);
    for (int i = 0; i < n; ++i) cin >> x[i];
    if (n == 0) { cout << 0 << '\n'; return 0; }
    sort(x.begin(), x.end());

    long long ans = 0;

    // dp[l][r][0]: end at l; [l][1]: end at r
    vector<vector<array<long long,2>>> dp(n, vector<array<long long,2>>(n));

    for (int K = 1; K <= n; ++K) {
        for (int i = 0; i < n; ++i) {
            dp[i][i][0] = dp[i][i][1] = K * llabs(x[i]);
        }
        for (int len = 2; len <= K; ++len) {
            for (int l = 0; l + len - 1 < n; ++l) {
                int r = l + len - 1;
                long long w = K - len + 1; // weight of this incoming segment
                dp[l][r][0] = min(
                    dp[l+1][r][0] + w * (x[l+1] - x[l]),
                    dp[l+1][r][1] + w * (x[r] - x[l]));
                dp[l][r][1] = min(
                    dp[l][r-1][0] + w * (x[r] - x[l]),
                    dp[l][r-1][1] + w * (x[r] - x[r-1]));
            }
        }
        for (int l = 0; l + K - 1 < n; ++l) {
            int r = l + K - 1;
            long long cost = min(dp[l][r][0], dp[l][r][1]);
            ans = max(ans, K * m - cost);
        }
    }
    cout << ans << '\n';
    return 0;
}
// Time: O(N^3), Memory: O(N^2)
