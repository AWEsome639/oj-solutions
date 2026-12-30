#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const long long MOD = 1000000007LL;
    const int MAXN = 100000;

    // dp[n] counts ways to pair or leave single n people.
    // dp[n] = dp[n - 1] + (n - 1) * dp[n - 2]
    vector<long long> dp(MAXN + 1, 0);
    dp[0] = 1;
    dp[1] = 1;

    for (int i = 2; i <= MAXN; ++i) {
        dp[i] = (dp[i - 1] + (long long)(i - 1) * dp[i - 2]) % MOD;
    }

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;
        cout << dp[n] << '\n';
    }

    return 0;
}
