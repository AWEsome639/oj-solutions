#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N = 63;

    // g[n][k] = number of length-n binary strings whose longest run of ones is at most k
    static unsigned long long g[N + 1][N + 1];

    for (int k = 0; k <= N; ++k) {
        // dp[j] = number of valid prefixes of current length ending with exactly j ones
        unsigned long long dp[N + 2], ndp[N + 2];
        for (int j = 0; j <= k; ++j) dp[j] = 0;
        dp[0] = 1;
        g[0][k] = 1;

        for (int i = 1; i <= N; ++i) {
            unsigned long long total = 0;
            for (int j = 0; j <= k; ++j) total += dp[j];

            for (int j = 0; j <= k; ++j) ndp[j] = 0;
            ndp[0] = total;                        // append a zero, run resets
            for (int j = 1; j <= k; ++j) ndp[j] = dp[j - 1];  // append a one

            unsigned long long sum = 0;
            for (int j = 0; j <= k; ++j) {
                dp[j] = ndp[j];
                sum += ndp[j];
            }
            g[i][k] = sum;
        }
    }

    for (int n = 1; n <= N; ++n) {
        for (int k = 0; k <= n; ++k) {
            // exactly k = (at most k) - (at most k-1)
            unsigned long long val = (k == 0) ? g[n][0] : (g[n][k] - g[n][k - 1]);
            if (k) cout << ' ';
            cout << val;
        }
        cout << '\n';
    }
    return 0;
}
