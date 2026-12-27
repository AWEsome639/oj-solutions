#include <bits/stdc++.h>
using namespace std;

const int MOD = 12345678;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    // dp[i][j][a][b] : i boys used, j girls used,
    // a = max excess of boys over girls over all suffixes ending at current position
    // b = max excess of girls over boys over all suffixes ending at current position
    // a,b in [0,k]
    // Use rolling for i dimension to save memory.
    static int dp[2][151][21][21];
    memset(dp, 0, sizeof(dp));

    dp[0][0][0][0] = 1;

    for (int i = 0; i <= n; ++i) {
        int cur = i & 1;
        int nxt = cur ^ 1;
        // clear next layer
        for (int j = 0; j <= m; ++j)
            for (int a = 0; a <= k; ++a)
                for (int b = 0; b <= k; ++b)
                    dp[nxt][j][a][b] = 0;

        for (int j = 0; j <= m; ++j) {
            for (int a = 0; a <= k; ++a) {
                for (int b = 0; b <= k; ++b) {
                    int val = dp[cur][j][a][b];
                    if (val == 0) continue;

                    // append boy
                    if (i < n) {
                        int na = a + 1;
                        int nb = max(0, b - 1);
                        if (na <= k) {
                            dp[nxt][j][na][nb] = (dp[nxt][j][na][nb] + val) % MOD;
                        }
                    }

                    // append girl
                    if (j < m) {
                        int nb = b + 1;
                        int na = max(0, a - 1);
                        if (nb <= k) {
                            dp[cur][j + 1][na][nb] = (dp[cur][j + 1][na][nb] + val) % MOD;
                        }
                    }
                }
            }
        }
    }

    int ans = 0;
    for (int a = 0; a <= k; ++a)
        for (int b = 0; b <= k; ++b)
            ans = (ans + dp[n & 1][m][a][b]) % MOD;

    cout << ans << '\n';
    return 0;
}
