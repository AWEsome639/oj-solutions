#include <bits/stdc++.h>
// Coin change DP for allowed coins: 1, 6^k, 9^k (k>=1)
using namespace std;

int main() {
    int N;
    cin >> N;

    // Precompute all coin denominations <= N
    vector<int> coins = {1};
    for (int x = 6; x <= N; ) {
        coins.push_back(x);
        if (x > N / 6) break;
        x *= 6;
    }
    for (int x = 9; x <= N; ) {
        coins.push_back(x);
        if (x > N / 9) break;
        x *= 9;
    }

    // DP: dp[i] = min operations to get i yen
    vector<int> dp(N + 1, INT_MAX);
    dp[0] = 0;
    for (int i = 1; i <= N; ++i) {
        for (int c : coins) {
            if (i - c >= 0 && dp[i - c] + 1 < dp[i]) {
                dp[i] = dp[i - c] + 1;
            }
        }
    }
    cout << dp[N] << endl;
    return 0;
}
