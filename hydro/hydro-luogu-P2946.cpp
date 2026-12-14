#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, F;
    if (!(cin >> N >> F)) return 0;

    const long long MOD = 100000000LL;

    // dp[r] = number of subsets whose sum modulo F equals r
    vector<long long> dp(F, 0), ndp(F, 0);
    dp[0] = 1;  // empty subset

    for (int i = 0; i < N; ++i) {
        long long x;
        cin >> x;
        int rem = static_cast<int>(x % F);

        ndp = dp;
        for (int r = 0; r < F; ++r) {
            if (dp[r] == 0) continue;

            int nr = r + rem;
            if (nr >= F) nr -= F;

            ndp[nr] += dp[r];
            if (ndp[nr] >= MOD) ndp[nr] -= MOD;
        }
        dp.swap(ndp);
    }

    // Remove the empty subset
    long long ans = dp[0] - 1;
    if (ans < 0) ans += MOD;

    cout << ans << '\n';
    return 0;
}
