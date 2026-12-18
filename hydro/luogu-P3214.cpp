#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

/* MOD = 10^8 + 7, verified prime, so Fermat inverse for m! is valid. */
static const ll MOD = 100000007LL;

ll pw(ll b, ll e, ll mod) {
    ll r = 1 % mod;
    b %= mod;
    while (e > 0) {
        if (e & 1) r = r * b % mod;
        b = b * b % mod;
        e >>= 1;
    }
    return r;
}

/*
Let c = 2^n - 1 be the number of nonempty subsets.
h[i] = number of ordered i-tuples of distinct nonempty subsets whose
       XOR (parity vector of every element) is zero.
Fix the first i-1 entries, then the last one is forced to be their XOR.
  total choices for first i-1 distinct nonempty: P(c, i-1)
  bad case 1: forced value is empty      -> h[i-1] ordered tuples
  bad case 2: forced value repeats some entry j among the first i-1:
              the other i-2 entries already XOR to zero (h[i-2] ways),
              pick position j (i-1 ways), pick the common value from
              the c-(i-2) nonempty subsets not used by those i-2.
  h[i] = P(c,i-1) - h[i-1] - (i-1)*(c-i+2)*h[i-2]
Each unordered collection of m distinct segments is produced m! times,
so the answer is h[m] / m! (mod MOD).
*/

int main() {
    ll n, m;
    if (scanf("%lld %lld", &n, &m) != 2) return 0;

    /* Need m distinct nonempty subsets, so m <= 2^n - 1. */
    if (n <= 30) {
        ll lim = (1LL << n) - 1;
        if (m > lim) { printf("0\n"); return 0; }
    }

    ll c = (pw(2, n, MOD) - 1 + MOD) % MOD;

    ll prev2 = 0;   /* h[i-2], placeholder for i = 1 */
    ll prev1 = 1;   /* h[i-1], starts with h[0] = 1 */
    ll prod = 1;    /* P(c, i-1) */
    ll hi = 0;

    for (ll i = 1; i <= m; i++) {
        ll f = ((c - (i - 2)) % MOD + MOD) % MOD;   /* factor c-i+2 */
        if (i > 1) prod = prod * f % MOD;
        ll term = 0;
        if (i >= 2) term = (i - 1) % MOD * f % MOD * prev2 % MOD;
        hi = ((prod - prev1 - term) % MOD + MOD) % MOD;
        prev2 = prev1;
        prev1 = hi;
    }

    ll fact = 1;
    for (ll i = 2; i <= m; i++) fact = fact * i % MOD;
    ll ans = hi * pw(fact, MOD - 2, MOD) % MOD;
    printf("%lld\n", ans);
    return 0;
}
