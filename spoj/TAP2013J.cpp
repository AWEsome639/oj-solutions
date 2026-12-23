#include <bits/stdc++.h>
using namespace std;
const int MOD = 1000000007;
const int MAXN = 1000;
static int dp[MAXN + 1][MAXN + 1];
int main() {
    dp[0][0] = 1;
    for (int n = 1; n <= MAXN; ++n) {
        for (int k = 1; k <= n; ++k) {
            long long v = dp[n - 1][k - 1];
            if (k <= n - k) v += dp[n - k][k];
            dp[n][k] = (int)(v % MOD);
        }
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N;
        scanf("%d", &N);
        long long ans = 0;
        for (int k = 1; k <= N; ++k) {
            if ((N - k) & 1) {
                ans += dp[N][k];
                if (ans >= MOD) ans -= MOD;
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}
