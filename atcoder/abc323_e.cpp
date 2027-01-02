#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 998244353;
long long pw(long long a, long long e) { long long r = 1; a %= MOD; while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; } return r; }

int main() {
    int N, X;
    if (scanf("%d %d", &N, &X) != 2) return 0;
    vector<int> T(N);
    for (int i = 0; i < N; i++) scanf("%d", &T[i]);
    long long invN = pw(N, MOD - 2);
    vector<long long> dp(X + 1, 0);
    dp[0] = 1;
    for (int t = 1; t <= X; t++) {
        long long s = 0;
        for (int i = 0; i < N; i++) {
            if (T[i] <= t) {
                s += dp[t - T[i]];
                if (s >= MOD) s -= MOD;
            }
        }
        dp[t] = s * invN % MOD;
    }
    long long ans = 0;
    int lo = X - T[0] + 1;
    if (lo < 0) lo = 0;
    for (int t = lo; t <= X; t++) {
        ans += dp[t];
        if (ans >= MOD) ans -= MOD;
    }
    ans = ans * invN % MOD;
    printf("%lld\n", ans);
    return 0;
}
