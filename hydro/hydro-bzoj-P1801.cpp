#include <bits/stdc++.h>
using namespace std;

const int MOD = 9999973;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    // dp[j][k] = number of ways after processing some rows,
    // with j columns having exactly 1 cannon, k columns having exactly 2 cannons.
    // Columns with 0 cannons: m - j - k.
    vector<vector<long long>> dp(m + 1, vector<long long>(m + 1, 0));
    dp[0][0] = 1;

    for (int row = 0; row < n; ++row) {
        vector<vector<long long>> ndp(m + 1, vector<long long>(m + 1, 0));
        for (int j = 0; j <= m; ++j) {
            for (int k = 0; j + k <= m; ++k) {
                long long cur = dp[j][k];
                if (cur == 0) continue;
                int zero = m - j - k;

                // place 0 cannons in this row
                ndp[j][k] = (ndp[j][k] + cur) % MOD;

                // place 1 cannon
                if (zero > 0) {
                    // choose a 0-cannon column -> becomes 1
                    ndp[j + 1][k] = (ndp[j + 1][k] + cur * zero) % MOD;
                }
                if (j > 0) {
                    // choose a 1-cannon column -> becomes 2
                    ndp[j - 1][k + 1] = (ndp[j - 1][k + 1] + cur * j) % MOD;
                }

                // place 2 cannons
                if (zero >= 2) {
                    // two 0-cannon columns -> both become 1
                    long long ways = (long long)zero * (zero - 1) / 2 % MOD;
                    ndp[j + 2][k] = (ndp[j + 2][k] + cur * ways) % MOD;
                }
                if (zero >= 1 && j >= 1) {
                    // one 0-cannon and one 1-cannon -> both become 2
                    long long ways = (long long)zero * j % MOD;
                    ndp[j][k + 1] = (ndp[j][k + 1] + cur * ways) % MOD;
                }
                if (j >= 2) {
                    // two 1-cannon columns -> both become 2
                    long long ways = (long long)j * (j - 1) / 2 % MOD;
                    ndp[j - 2][k + 2] = (ndp[j - 2][k + 2] + cur * ways) % MOD;
                }
            }
        }
        dp = move(ndp);
    }

    long long ans = 0;
    for (int j = 0; j <= m; ++j) {
        for (int k = 0; j + k <= m; ++k) {
            ans = (ans + dp[j][k]) % MOD;
        }
    }

    cout << ans << '\n';
    return 0;
}
