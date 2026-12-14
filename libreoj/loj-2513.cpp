#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long pw(long long a, long long b) {
    long long r = 1; a %= MOD;
    while (b) { if (b & 1) r = r * a % MOD; a = a * a % MOD; b >>= 1; }
    return r;
}

int n, p;
long long m, k;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        scanf("%d %d %lld %lld", &n, &p, &m, &k);
        if (k == 0) { printf("-1\n"); continue; }
        vector<long long> d(n + 1, 0);
        long long q, r, invR;
        if (m == 0) {
            if (k <= n) d[k] = 1;
            q = 1; r = 0;
        } else {
            long long invM1 = pw(m + 1, MOD - 2);
            q = invM1;
            r = m % MOD * invM1 % MOD;
            invR = pw(r, MOD - 2);
            d[0] = pw(r, k);
            long long lim = min(k, (long long)n);
            for (long long j = 0; j < lim; j++) {
                d[j + 1] = d[j] * ((k - j) % MOD) % MOD
                           * pw(j + 1, MOD - 2) % MOD
                           * q % MOD * invR % MOD;
            }
        }
        vector<vector<long long>> a(n + 1, vector<long long>(n + 2, 0));
        vector<long long> rhs(n + 1, 1);
        for (int i = 1; i <= n; i++) {
            a[i][i] = 1;
            if (i < n) {
                a[i][i] = (a[i][i] - (d[0] * r % MOD + d[1] * q % MOD) % MOD + MOD) % MOD;
                a[i][i + 1] = (a[i][i + 1] - d[0] * q % MOD + MOD) % MOD;
                int lim = min((long long)i, k);
                for (int t = 1; t <= lim; t++) {
                    long long coef = (d[t] * r % MOD + d[t - 1] * q % MOD) % MOD;
                    a[i][i - t] = (a[i][i - t] - coef + MOD) % MOD;
                }
            } else {
                a[n][n] = (a[n][n] - d[0] + MOD) % MOD;
                int lim = min((long long)n, k);
                for (int t = 1; t <= lim; t++) {
                    a[n][n - t] = (a[n][n - t] - d[t] + MOD) % MOD;
                }
            }
        }
        // banded elimination, row i keeps columns i, i+1
        for (int i = 1; i <= n; i++) {
            long long inv = pw(a[i][i], MOD - 2);
            for (int j = i + 1; j <= n; j++) {
                if (a[j][i] == 0) continue;
                long long f = a[j][i] * inv % MOD;
                for (int kk = i; kk <= min(i + 1, n); kk++)
                    a[j][kk] = (a[j][kk] - f * a[i][kk] % MOD + MOD) % MOD;
                rhs[j] = (rhs[j] - f * rhs[i] % MOD + MOD) % MOD;
            }
        }
        vector<long long> E(n + 1, 0);
        E[n] = rhs[n] * pw(a[n][n], MOD - 2) % MOD;
        for (int i = n - 1; i >= 1; i--) {
            long long v = (rhs[i] - a[i][i + 1] * E[i + 1] % MOD + MOD) % MOD;
            E[i] = v * pw(a[i][i], MOD - 2) % MOD;
        }
        printf("%lld\n", E[p]);
    }
    return 0;
}
// Time: O(T n^2), Memory: O(n^2)
