#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, K, D;
    cin >> N >> K >> D;
    vector<long long> a(N);
    for (int i = 0; i < N; i++) cin >> a[i];

    // dp[i][j][r] = max sum using i elements, j chosen, sum % D == r
    // Use -1 as unreachable sentinel
    const long long NEG = -1;
    // dp[j][r] for current prefix
    vector<vector<long long>> dp(K + 1, vector<long long>(D, NEG));
    dp[0][0] = 0;

    for (int idx = 0; idx < N; idx++) {
        // new dp, iterate j descending to avoid reuse
        auto ndp = dp;
        for (int j = K - 1; j >= 0; j--) {
            for (int r = 0; r < D; r++) {
                if (dp[j][r] == NEG) continue;
                int nr = (int)((r + a[idx] % D) % D);
                long long ns = dp[j][r] + a[idx];
                if (ns > ndp[j + 1][nr]) ndp[j + 1][nr] = ns;
            }
        }
        dp = ndp;
    }

    long long ans = dp[K][0];
    if (ans == NEG) cout << -1 << endl;
    else cout << ans << endl;
    return 0;
}
