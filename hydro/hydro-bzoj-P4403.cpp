// BZOJ P4403 / Hydro bzoj-P4403 : Sequence Statistics
// Count non-decreasing sequences with length in [1, n] and values in [l, r],
// modulo 1000003.
//
// Derivation
// ----------
// Let m = r - l + 1 be the size of the value alphabet.
// A non-decreasing sequence of length k is exactly a multiset of size k
// chosen from m values (write the values in sorted order).  The number of
// such multisets is C(k + m - 1, k).
//
// We need sum_{k=1..n} C(k + m - 1, k).  By the hockey-stick identity
// (Pascal summed over the upper index):
//     sum_{k=0..n} C(k + m - 1, k) = C(n + m, n).
// The k = 0 term equals C(m - 1, 0) = 1 (m >= 1), hence
//     answer = C(n + m, n) - 1   (mod 1000003).
//
// n + m can be as large as 2 * 10^9 and the modulus p = 1000003 is prime,
// so Lucas' theorem is used:
//     C(N, K) = prod_i C(N_i, K_i) (mod p),
// where N_i, K_i are base-p digits.  Only a factorial table up to p - 1
// is needed (about 8 MB for two int arrays).
//
// Overflow notes
// --------------
// n, m <= 10^9, so n + m <= 2 * 10^9 < INT_MAX = 2147483647: the sum fits
// in a signed 32-bit int, but long long is used for clarity.  The largest
// product inside the factorial loop is (p-2) * (p-1) ~ 10^12, which needs
// long long (an int would overflow far below the constraint boundary).
// Complexity: O(p + T * log_p(N)) time, O(p) memory.

#include <cstdio>

typedef long long ll;

static const int MOD = 1000003;  // prime
static int fact[MOD];
static int invfact[MOD];

static ll mod_pow(ll a, ll e) {
    ll r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

static int comb_small(int n, int k) {
    if (k < 0 || k > n) return 0;
    return (int)((ll)fact[n] * invfact[k] % MOD * invfact[n - k] % MOD);
}

static int comb_lucas(ll n, ll k) {
    if (k < 0 || k > n) return 0;
    ll res = 1;
    while (n > 0 || k > 0) {
        int ni = (int)(n % MOD);
        int ki = (int)(k % MOD);
        if (ki > ni) return 0;
        res = res * comb_small(ni, ki) % MOD;
        n /= MOD;
        k /= MOD;
    }
    return (int)res;
}

int main(void) {
    fact[0] = 1;
    for (int i = 1; i < MOD; ++i) fact[i] = (int)((ll)fact[i - 1] * i % MOD);
    invfact[MOD - 1] = (int)mod_pow(fact[MOD - 1], MOD - 2);
    for (int i = MOD - 1; i > 0; --i) invfact[i - 1] = (int)((ll)invfact[i] * i % MOD);

    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T-- > 0) {
        ll n, l, r;
        if (scanf("%lld %lld %lld", &n, &l, &r) != 3) return 0;
        ll m = r - l + 1;
        int ans = comb_lucas(n + m, n);
        ans = (ans - 1 + MOD) % MOD;
        printf("%d\n", ans);
    }
    return 0;
}
