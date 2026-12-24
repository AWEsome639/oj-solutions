#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        string a, b; int K;
        cin >> a >> b >> K;
        int n = (int)a.size(), m = (int)b.size();
        const int NEG = -1000000000;
        if (K > n || K > m) { cout << 0 << "\n"; continue; }
        // dp[j][k] = max happiness using prefixes of a (up to i) and b (up to j) with length k
        static int dp[105][105];
        for (int j = 0; j <= m; ++j) for (int k = 0; k <= K; ++k) dp[j][k] = NEG;
        for (int j = 0; j <= m; ++j) dp[j][0] = 0;
        for (int i = 1; i <= n; ++i) {
            static int ndp[105][105];
            for (int j = 0; j <= m; ++j) for (int k = 0; k <= K; ++k) ndp[j][k] = dp[j][k]; // skip a[i-1]: carry dp for same j
            // We'll fill j from 0..m
            for (int j = 0; j <= m; ++j) for (int k = 0; k <= K; ++k) ndp[j][k] = dp[j][k];
            for (int j = 1; j <= m; ++j) {
                for (int k = 0; k <= K; ++k) {
                    int best = max(dp[j][k], ndp[j-1][k]);
                    if (a[i-1] == b[j-1] && k >= 1 && dp[j-1][k-1] > NEG / 2) {
                        best = max(best, dp[j-1][k-1] + (int)a[i-1]);
                    }
                    ndp[j][k] = best;
                }
            }
            for (int j = 0; j <= m; ++j) for (int k = 0; k <= K; ++k) dp[j][k] = ndp[j][k];
        }
        int ans = dp[m][K];
        if (ans < 0) ans = 0;
        cout << ans << "\n";
    }
    return 0;
}
