#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1000000007LL;
const int MAXN = 100;

// fall_[a][b] = a * (a-1) * ... * (a-b+1) mod MOD
static ll fall_[MAXN + 1][MAXN + 1];
// ans_[n][k] = permutations of n elements whose every cycle length is in [2, k]
static ll ans_[MAXN + 1][MAXN + 1];

int main() {
    // Precompute falling factorials.
    for (int a = 0; a <= MAXN; ++a) {
        fall_[a][0] = 1;
        for (int b = 1; b <= a; ++b) {
            fall_[a][b] = fall_[a][b - 1] * (ll)(a - b + 1) % MOD;
        }
        for (int b = a + 1; b <= MAXN; ++b) fall_[a][b] = 0;
    }

    // For every upper bound k, run the DP over n.
    for (int k = 2; k <= MAXN; ++k) {
        vector<ll> dp(MAXN + 1, 0);
        dp[0] = 1;
        for (int n = 1; n <= MAXN; ++n) {
            ll sum = 0;
            int lim = min(k, n);
            for (int j = 2; j <= lim; ++j) {
                // Element 1 sits on a cycle of length j: pick the other
                // j-1 members, then order them around the cycle.
                sum = (sum + fall_[n - 1][j - 1] * dp[n - j]) % MOD;
            }
            dp[n] = sum;
        }
        for (int n = 0; n <= MAXN; ++n) ans_[n][k] = dp[n];
    }

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, k;
        cin >> n >> k;
        cout << ans_[n][k] << "\n";
    }
    return 0;
}
