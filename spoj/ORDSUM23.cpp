#include <bits/stdc++.h>
using namespace std;

// MOD value
const int MOD = 1000000007;
// Maximum N as per constraints
const int MAXN = 1000000;

// dp[n] = number of ways to write n as ordered sum of 2 and/or 3
int dp[MAXN + 1];

int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Base cases
    dp[0] = 1; // 0 can be represented by empty sum
    // dp[1] = 0 by default (cannot be formed)
    // dp[2] = 1 (2)
    // dp[3] = 1 (3)
    for (int n = 2; n <= MAXN; ++n) {
        if (n - 2 >= 0) dp[n] = (dp[n] + dp[n - 2]) % MOD;
        if (n - 3 >= 0) dp[n] = (dp[n] + dp[n - 3]) % MOD;
    }

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        cout << dp[N] << '\n';
    }
    return 0;
}
