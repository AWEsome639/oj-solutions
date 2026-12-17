#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;
const int MAXN = 1000000;

static inline long long mod_pow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e > 0) {
        if (e & 1LL) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    static int mu[MAXN + 1];
    static int primes[MAXN + 1];
    static bool is_comp[MAXN + 1];

    int pc = 0;
    mu[1] = 1;
    for (int i = 2; i <= MAXN; ++i) {
        if (!is_comp[i]) {
            primes[pc++] = i;
            mu[i] = -1;
        }
        for (int j = 0; j < pc; ++j) {
            long long v = 1LL * i * primes[j];
            if (v > MAXN) break;
            is_comp[v] = true;
            if (i % primes[j] == 0) {
                mu[v] = 0;
                break;
            } else {
                mu[v] = -mu[i];
            }
        }
    }

    static long long fib[MAXN + 1];
    fib[0] = 0;
    fib[1] = 1;
    for (int i = 2; i <= MAXN; ++i) {
        fib[i] = fib[i - 1] + fib[i - 2];
        if (fib[i] >= MOD) fib[i] -= MOD;
    }

    static long long prod[MAXN + 1];
    static long long invfib[MAXN + 1];

    prod[0] = 1;
    for (int i = 1; i <= MAXN; ++i) {
        prod[i] = prod[i - 1] * fib[i] % MOD;
    }

    long long cur = mod_pow(prod[MAXN], MOD - 2);
    for (int i = MAXN; i >= 1; --i) {
        invfib[i] = cur * prod[i - 1] % MOD;
        cur = cur * fib[i] % MOD;
    }

    static long long g[MAXN + 1];
    for (int i = 1; i <= MAXN; ++i) g[i] = 1;

    // g[T] = product over d | T of fib[d]^mu[T/d]
    for (int d = 1; d <= MAXN; ++d) {
        long long fv = fib[d];
        long long iv = invfib[d];
        for (int k = 1, j = d; j <= MAXN; ++k, j += d) {
            int m = mu[k];
            if (m == 1) {
                g[j] = g[j] * fv % MOD;
            } else if (m == -1) {
                g[j] = g[j] * iv % MOD;
            }
        }
    }

    static long long pref[MAXN + 1];
    static long long invpref[MAXN + 1];

    pref[0] = 1;
    for (int i = 1; i <= MAXN; ++i) {
        pref[i] = pref[i - 1] * g[i] % MOD;
    }

    invpref[MAXN] = mod_pow(pref[MAXN], MOD - 2);
    for (int i = MAXN; i >= 1; --i) {
        invpref[i - 1] = invpref[i] * g[i] % MOD;
    }

    while (T--) {
        int n, m;
        cin >> n >> m;
        if (n > m) swap(n, m);

        long long ans = 1;
        int l = 1;
        while (l <= n) {
            int qn = n / l;
            int qm = m / l;
            int r1 = n / qn;
            int r2 = m / qm;
            int r = r1 < r2 ? r1 : r2;

            long long seg = pref[r] * invpref[l - 1] % MOD;
            long long e = 1LL * qn * qm;
            ans = ans * mod_pow(seg, e) % MOD;

            l = r + 1;
        }

        cout << ans << '\n';
    }

    return 0;
}
