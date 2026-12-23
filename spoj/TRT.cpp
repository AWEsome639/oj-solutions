#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> v(n);
    for (int i = 0; i < n; ++i) cin >> v[i];

    // dp[i] = best revenue from subarray [i, i+len-1]
    // base: len = 1, the single treat is sold on day n
    vector<long long> dp(n, 0), ndp(n, 0);
    for (int i = 0; i < n; ++i) dp[i] = v[i] * (long long)n;

    for (int len = 2; len <= n; ++len) {
        long long day = n - len + 1;  // day on which one end is taken first
        for (int i = 0; i + len - 1 < n; ++i) {
            long long takeLeft = v[i] * day + dp[i + 1];
            long long takeRight = v[i + len - 1] * day + dp[i];
            ndp[i] = max(takeLeft, takeRight);
        }
        dp.swap(ndp);
    }

    cout << dp[0] << "\n";
    return 0;
}
