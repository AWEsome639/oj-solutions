#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD = 100000007;

ll powmod(ll a, ll e) {
    ll r = 1; a %= MOD;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}

// Count unordered sets of m distinct nonempty subsets of {1..n} with all element counts even.
// f[i] = ordered i-tuples: f[0]=1;
// f[i] = P(S,i-1) - f[i-1] - (i-1)*(S-i+2)*f[i-2], S=2^n-1.
// Answer = f[m] / m! mod MOD.
int main() {
    int n, m;
    if (scanf("%d%d", &n, &m) != 2) return 0;
    if (n <= 30) {
        long long total = (1LL << n) - 1;
        if (m > total) { puts("0"); return 0; }
    }
    ll S = powmod(2, n); // S = 2^n - 1 mod MOD
    S = (S - 1 + MOD) % MOD;
    // factorial m!
    ll fac = 1;
    for (int i = 1; i <= m; ++i) fac = fac * i % MOD;
    ll ifac = powmod(fac, MOD - 2);

    vector<ll> f(m + 2, 0);
    f[0] = 1;
    if (m >= 1) f[1] = 0;
    ll perm = S; // P(S, i-1) for i = 2
    for (int i = 2; i <= m; ++i) {
        ll term1 = perm;
        ll factor = (S - (i - 2)) % MOD;
        if (factor < 0) factor += MOD;
        ll term2 = (ll)(i - 1) % MOD * factor % MOD;
        ll val = (term1 - f[i - 1] - term2 * f[i - 2]) % MOD;
        if (val < 0) val += MOD;
        if (val < 0) val += MOD;
        f[i] = val;
        // update perm for next i: multiply by (S - (i-1))
        if (i < m) {
            ll nf = (S - (i - 1)) % MOD;
            if (nf < 0) nf += MOD;
            perm = perm * nf % MOD;
        }
    }
    ll ans = f[m] * ifac % MOD;
    printf("%lld\n", ans);
    return 0;
}
