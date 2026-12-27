#include <bits/stdc++.h>
using namespace std;

// ASCII only comments

// dp[n][k]: number of valid strings of length n using first k letters
// dp[n][k] = dp[n-1][k]*k + dp[n-1][k-1], with dp[0][0]=1

int main() {
    int T;
    cin >> T;
    vector<int> ns(T);
    int maxn = 0;
    for (int i = 0; i < T; ++i) {
        cin >> ns[i];
        maxn = max(maxn, ns[i]);
    }
    // dp[n][k]: n=0..maxn, k=0..maxn
    vector<vector<long long>> dp(maxn+1, vector<long long>(maxn+1, 0));
    dp[0][0] = 1;
    for (int n = 1; n <= maxn; ++n) {
        for (int k = 1; k <= n; ++k) {
            // append one of k letters to string of length n-1 with k letters
            dp[n][k] += dp[n-1][k] * k;
            // introduce new letter (k-th letter) at last position
            dp[n][k] += dp[n-1][k-1];
        }
    }
    for (int i = 0; i < T; ++i) {
        long long ans = 0;
        for (int k = 1; k <= ns[i]; ++k) {
            ans += dp[ns[i]][k];
        }
        cout << ans << endl;
    }
    return 0;
}
