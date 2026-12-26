#include <bits/stdc++.h>
using namespace std;

// Modulo
const int MOD = 998244353;

int main() {
    int N, M, K;
    cin >> N >> M >> K;

    // dp[i][s]: number of ways to fill first i numbers with sum s
    vector<vector<int>> dp(N+1, vector<int>(K+1, 0));
    dp[0][0] = 1;

    for (int i = 0; i < N; ++i) {
        for (int s = 0; s <= K; ++s) {
            if (dp[i][s] == 0) continue;
            for (int a = 1; a <= M; ++a) {
                if (s + a <= K) {
                    dp[i+1][s+a] += dp[i][s];
                    if (dp[i+1][s+a] >= MOD) dp[i+1][s+a] -= MOD;
                }
            }
        }
    }

    int ans = 0;
    for (int s = 0; s <= K; ++s) {
        ans += dp[N][s];
        if (ans >= MOD) ans -= MOD;
    }
    cout << ans << endl;
    return 0;
}
