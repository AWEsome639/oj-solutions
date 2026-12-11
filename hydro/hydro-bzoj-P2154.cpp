#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MOD = 20101009;
static const int MAXV = 10000000;

// g[T] = T * prod_{p | T} (1 - p)  (mod MOD), multiplicative with
// g(1) = 1 and g(p^a) = p^a * (1 - p).
static int g[MAXV + 1];
static int pref[MAXV + 1];          // prefix sums of g (mod MOD)
static unsigned char comp[MAXV + 1];
static int primes[664580];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    if (n > m) { int t = n; n = m; m = t; }
    int N = n;
    if (N < 1) { printf("0\n"); return 0; }

    // Euler sieve: derive g by multiplicativity.
    int pc = 0;
    g[1] = 1;
    for (int i = 2; i <= N; i++) {
        if (!comp[i]) {
            primes[pc++] = i;
            int im = i % MOD;
            g[i] = (int)((ll)im * ((1 - im + MOD) % MOD) % MOD);
        }
        for (int j = 0; j < pc; j++) {
            int p = primes[j];
            if ((ll)i * p > N) break;
            comp[i * p] = 1;
            if (i % p == 0) { g[i * p] = (int)((ll)g[i] * p % MOD); break; }
            g[i * p] = (int)((ll)g[i] * g[p] % MOD);
        }
    }

    pref[0] = 0;
    for (int i = 1; i <= N; i++) {
        int v = pref[i - 1] + g[i];
        if (v >= MOD) v -= MOD;
        pref[i] = v;
    }

    // ans = sum_{T=1..min(n,m)} g[T] * S(n/T) * S(m/T), S(x)=x(x+1)/2.
    // Group consecutive T with equal floor(n/T) and floor(m/T).
    ll ans = 0;
    for (int l = 1, r; l <= N; l = r + 1) {
        int a = n / l, b = m / l;
        int r1 = n / a, r2 = m / b;
        r = r1 < r2 ? r1 : r2;
        ll s1 = (ll)a * (a + 1) / 2 % MOD;
        ll s2 = (ll)b * (b + 1) / 2 % MOD;
        int sum = pref[r] - pref[l - 1];
        if (sum < 0) sum += MOD;
        ans = (ans + (ll)sum * s1 % MOD * s2) % MOD;
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
