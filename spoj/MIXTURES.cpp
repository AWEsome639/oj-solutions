#include <bits/stdc++.h>
using namespace std;

// MIXTURES - Mixtures
// Interval DP: dp[i][j] = min smoke to mix i..j into one
// sum[i][j] = (a[i] + ... + a[j]) % 100

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n) {
        vector<int> a(n);
        for (int &x : a) cin >> x;

        // prefix sum for mod 100
        vector<int> pre(n + 1, 0);
        for (int i = 0; i < n; ++i)
            pre[i + 1] = (pre[i] + a[i]) % 100;

        // sum(i, j) = (pre[j+1] - pre[i] + 100) % 100
        auto sum = [&](int i, int j) {
            int s = pre[j + 1] - pre[i];
            if (s < 0) s += 100;
            return s % 100;
        };

        // dp[i][j]: min smoke to mix i..j
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int len = 2; len <= n; ++len) {
            for (int i = 0; i + len - 1 < n; ++i) {
                int j = i + len - 1;
                dp[i][j] = INT_MAX;
                for (int k = i; k < j; ++k) {
                    int left = dp[i][k];
                    int right = dp[k + 1][j];
                    int s = sum(i, k) * sum(k + 1, j);
                    dp[i][j] = min(dp[i][j], left + right + s);
                }
            }
        }
        cout << (n == 1 ? 0 : dp[0][n - 1]) << '\n';
    }
    return 0;
}
