#include <bits/stdc++.h>
using namespace std;

// FEAST - Feast Coins
// Choose a subset of coin values, each chosen value taken exactly k times (k >= 1),
// total sum = S. Count distinct ways. k must divide S; let T = S/k, then pick a
// subset of values v (with count c >= k) whose sum is T. 0/1 knapsack per k.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int tc = 1; tc <= T; ++tc) {
        long long S;
        int N;
        cin >> S >> N;
        vector<long long> v(N), c(N);
        for (int i = 0; i < N; ++i) cin >> v[i] >> c[i];

        long long ans = 0;
        for (long long k = 1; k <= S; ++k) {
            if (S % k != 0) continue;
            long long Tgt = S / k;
            if (Tgt < 1) continue;
            vector<long long> dp(Tgt + 1, 0);
            dp[0] = 1;
            for (int i = 0; i < N; ++i) {
                if (c[i] < k) continue;
                if (v[i] > Tgt) continue;
                for (long long j = Tgt; j >= v[i]; --j) {
                    dp[j] += dp[j - v[i]];
                }
            }
            ans += dp[Tgt];
        }
        cout << "Case " << tc << ": " << ans << '\n';
    }
    return 0;
}
