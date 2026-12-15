#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    freopen("sequence.in", "r", stdin);
    freopen("sequence.out", "w", stdout);
    int n, m, k;
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    vector<long long> v(m + 1);
    for (int i = 0; i <= m; ++i) scanf("%lld", &v[i]);

    vector<long long> fact(n + 1), invfact(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i % MOD;
    invfact[n] = modpow(fact[n], MOD - 2);
    for (int i = n; i >= 1; --i) invfact[i - 1] = invfact[i] * i % MOD;

    // powv[j][c] = v[j]^c
    vector<vector<long long>> powv(m + 1, vector<long long>(n + 1));
    for (int j = 0; j <= m; ++j) {
        powv[j][0] = 1;
        for (int c = 1; c <= n; ++c) powv[j][c] = powv[j][c - 1] * v[j] % MOD;
    }

    // dp[carry][ones][used]
    static long long dp[32][32][32];
    static long long ndp[32][32][32];
    dp[0][0][0] = 1;

    for (int j = 0; j <= m; ++j) {
        memset(ndp, 0, sizeof(ndp));
        for (int carry = 0; carry <= n; ++carry) {
            for (int ones = 0; ones <= k; ++ones) {
                for (int used = 0; used <= n; ++used) {
                    if (!dp[carry][ones][used]) continue;
                    for (int c = 0; used + c <= n; ++c) {
                        int tot = carry + c;
                        int nc = tot / 2;
                        int digit = tot % 2;
                        int nOnes = ones + digit;
                        if (nOnes > k) continue;
                        long long coef = powv[j][c] * invfact[c] % MOD;
                        ndp[nc][nOnes][used + c] = (ndp[nc][nOnes][used + c]
                            + dp[carry][ones][used] * coef) % MOD;
                    }
                }
            }
        }
        memcpy(dp, ndp, sizeof(dp));
    }

    long long ans = 0;
    for (int carry = 0; carry <= n; ++carry) {
        for (int ones = 0; ones <= k; ++ones) {
            if (!dp[carry][ones][n]) continue;
            int c = carry, o = ones;
            while (c > 0) { o += c % 2; c /= 2; }
            if (o <= k) ans = (ans + dp[carry][ones][n]) % MOD;
        }
    }
    ans = ans * fact[n] % MOD;
    printf("%lld\n", ans);
    return 0;
}

// Time: O(m * n^4), Memory: O(n^3)
