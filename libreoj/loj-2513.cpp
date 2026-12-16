#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long pw(long long a, long long b) {
    long long r = 1; a %= MOD;
    while (b) { if (b & 1) r = r * a % MOD; a = a * a % MOD; b >>= 1; }
    return r;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<long long> inv(1605, 0);
    inv[1] = 1;
    for (int i = 2; i < 1605; i++)
        inv[i] = (MOD - (MOD / i) * inv[MOD % i] % MOD) % MOD;

    while (T--) {
        int n, p;
        long long m, k;
        scanf("%d %d %lld %lld", &n, &p, &m, &k);
        // k=0: no damage ever.  m=0,k=1: from any i<n heal then damage -> i,
        // from n only drops to n-1; zero is never reached (except excluded n=p=k=1).
        if (k == 0 || (m == 0 && k <= 1)) { printf("-1\n"); continue; }
        if (m == 0) {
            // deterministic: from i<n heal to i+1 then lose k; from n lose k.
            vector<long long> E(n + 1, 0);
            for (int i = 1; i <= n; i++) {
                long long nxt = (i == n) ? (long long)n : (long long)i + 1;
                long long after = nxt - k;
                if (after < 0) after = 0;
                E[i] = E[(int)after] + 1;
                if (E[i] >= MOD) E[i] -= MOD;
            }
            printf("%lld\n", E[p]);
            continue;
        }
        long long q = pw(m + 1, MOD - 2);
        long long r = m % MOD * q % MOD;
        long long invR = pw(r, MOD - 2);
        int lim = (int)min<long long>(k, n);
        vector<long long> d(lim + 1, 0);
        d[0] = pw(r, k);
        long long qr = q * invR % MOD;
        for (int j = 0; j < lim; j++) {
            long long t = d[j] * ((k - j) % MOD) % MOD;
            t = t * inv[j + 1] % MOD;
            t = t * qr % MOD;
            d[j + 1] = t;
        }
        // f[i] = A[i]*x + B[i], x = f[1], f[0] = 0.
        vector<long long> A(n + 1, 0), B(n + 1, 0);
        A[1] = 1; B[1] = 0;
        long long invqd0 = pw(q * d[0] % MOD, MOD - 2);
        for (int i = 1; i < n; i++) {
            int up = (int)min<long long>(k, i);
            __int128 s1A = 0, s1B = 0, s2A = 0, s2B = 0;
            for (int t = 1; t <= up; t++) {
                long long dt = d[t];
                s1A += (__int128)dt * A[i - t];
                s1B += (__int128)dt * B[i - t];
                s2A += (__int128)dt * A[i + 1 - t];
                s2B += (__int128)dt * B[i + 1 - t];
            }
            long long S1A = (long long)(s1A % MOD);
            long long S1B = (long long)(s1B % MOD);
            long long S2A = (long long)(s2A % MOD);
            long long S2B = (long long)(s2B % MOD);
            long long eqA = (r * ((d[0] * A[i] + S1A) % MOD) + q * S2A) % MOD;
            long long nA = (A[i] - eqA) % MOD; if (nA < 0) nA += MOD;
            A[i + 1] = nA * invqd0 % MOD;
            long long eqB = (r * ((d[0] * B[i] % MOD + S1B) % MOD) + q * S2B) % MOD;
            long long nB = (B[i] - 1 - eqB) % MOD; if (nB < 0) nB += MOD;
            B[i + 1] = nB * invqd0 % MOD;
        }
        int up = (int)min<long long>(k, n - 1);
        __int128 ca = 0, cb = 0;
        for (int t = 0; t <= up; t++) {
            ca += (__int128)d[t] * A[n - t];
            cb += (__int128)d[t] * B[n - t];
        }
        long long cnA = (long long)(ca % MOD);
        long long cnB = (long long)(cb % MOD);
        long long den = (A[n] - cnA) % MOD; if (den < 0) den += MOD;
        long long rhs = (1 + cnB - B[n]) % MOD; if (rhs < 0) rhs += MOD;
        long long x = rhs * pw(den, MOD - 2) % MOD;
        long long ans = (A[p] * x + B[p]) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
