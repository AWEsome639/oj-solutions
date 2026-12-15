#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000000007;

int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    sort(a.begin(), a.end());
    int T = a[n - 1]; /* max value <= 5000 */

    vector<int> pow2(n + 1, 1);
    for (int i = 1; i <= n; ++i) {
        pow2[i] = (int)(2LL * pow2[i - 1] % MOD);
    }

    /* dp[s]: number of valid non-empty/empty? subsets of processed items
       whose selected sum is exactly s, with s < T.
       Once the selected sum reaches T, every remaining item may be taken
       or skipped freely, so those branches are closed immediately. */
    vector<int> dp(T, 0);
    dp[0] = 1;
    int maxS = 0;
    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        int x = a[i];
        int rem = n - 1 - i;
        for (int s = min(maxS, T - 1); s >= 0; --s) {
            if (!dp[s]) continue;
            if (x > s + 1) continue;
            int ns = s + x;
            if (ns >= T) {
                ans += (long long)dp[s] * pow2[rem] % MOD;
                if (ans >= (long long)MOD * MOD) ans %= MOD;
            } else {
                int v = dp[ns] + dp[s];
                if (v >= MOD) v -= MOD;
                dp[ns] = v;
            }
        }
        maxS = min(T - 1, maxS + x);
    }
    ans %= MOD;
    for (int s = 1; s < T; ++s) {
        ans += dp[s];
        if (ans >= MOD) ans -= MOD;
    }
    cout << ans % MOD << '\n';
    return 0;
}
/* Complexity: O(n * max(a_i)) time (<= 2.5e7), O(max(a_i)) memory.
   Key: a sorted chosen multiset represents every value in [1, sum] iff
   b_1 = 1 and b_i <= 1 + sum_{j<i} b_j. As soon as the chosen sum s reaches
   T = max(a), every later item x satisfies x <= T <= s, so the rest of the
   subset is unrestricted and contributes 2^(remaining items). */
