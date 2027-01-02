#include <bits/stdc++.h>
using namespace std;
typedef long long i64;
static const i64 MOD = 998244353;

// Sum of all x in [1,N] with popcount exactly K, modulo 998244353.
// Walk the 60 bits from high to low.  At a bit where N has 1 we may put 0 instead,
// which makes the prefix smaller; the i remaining lower bits are then free, so both
// their count and the sum of their values follow from binomial coefficients.

static i64 C[65][65];
static i64 pw2[65];

int main() {
    for (int i = 0; i <= 62; i++) {
        C[i][0] = 1;
        for (int j = 1; j <= i; j++) C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD;
    }
    pw2[0] = 1;
    for (int i = 1; i <= 62; i++) pw2[i] = pw2[i - 1] * 2 % MOD;
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        unsigned long long N;
        int K;
        scanf("%llu %d", &N, &K);
        i64 ans = 0;
        i64 pref = 0;          // value of the bits strictly above bit i (on the tight path)
        int cnt = 0;           // ones used so far on the tight path
        for (int i = 59; i >= 0; i--) {
            if ((N >> i) & 1ULL) {
                int r = i;                 // free bits: i-1 .. 0
                int need = K - cnt;
                if (need >= 0 && need <= r) {
                    i64 ways = C[r][need];
                    i64 lowsum = 0;
                    if (need >= 1) {
                        i64 waysBit = C[r - 1][need - 1];
                        i64 tot = (pw2[r] - 1 + MOD) % MOD;
                        lowsum = waysBit * tot % MOD;
                    }
                    // prefix after putting 0 at bit i is pref*2, occupying i+1 low bits
                    i64 contrib = (pref * 2 % MOD) * pw2[r] % MOD * ways % MOD;
                    contrib = (contrib + lowsum) % MOD;
                    ans = (ans + contrib) % MOD;
                }
                pref = (pref * 2 + 1) % MOD;
                cnt++;
            } else {
                pref = pref * 2 % MOD;
            }
        }
        if (cnt == K) ans = (ans + (i64)(N % MOD)) % MOD;
        printf("%lld\n", ans % MOD);
    }
    return 0;
}
