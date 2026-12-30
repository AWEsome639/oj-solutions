#include <cstdio>
const long long MOD = 1000000007LL;
const int MAXN = 40005;
static long long fact[MAXN], invf[MAXN];
long long pw(long long a, long long e) {
    long long r = 1; a %= MOD;
    while (e > 0) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
long long C(int n, int k) {
    if (k < 0 || k > n || n < 0) return 0;
    return fact[n] * invf[k] % MOD * invf[n - k] % MOD;
}
int main() {
    fact[0] = 1;
    for (int i = 1; i < MAXN; i++) fact[i] = fact[i - 1] * i % MOD;
    invf[MAXN - 1] = pw(fact[MAXN - 1], MOD - 2);
    for (int i = MAXN - 2; i >= 0; i--) invf[i] = invf[i + 1] * (i + 1) % MOD;
    int T; if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n, m, r; scanf("%d %d %d", &n, &m, &r);
        long long ans = 0;
        for (int i = 0; i <= n; i++) {
            for (int j = 0; j <= m; j++) {
                int cells = (n - i) * (m - j);
                if (cells < r) continue;
                long long term = C(n, i) * C(m, j) % MOD * C(cells, r) % MOD;
                if ((i + j) & 1) ans -= term; else ans += term;
            }
        }
        ans %= MOD; if (ans < 0) ans += MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
