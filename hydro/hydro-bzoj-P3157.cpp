#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const ll MOD = 1000000007LL;

/* Binary exponentiation modulo MOD. */
static ll modpow(ll b, ll e)
{
    ll r = 1 % MOD;
    b %= MOD;
    if (b < 0) b += MOD;
    while (e > 0) {
        if (e & 1LL) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

/* Answer for one pair (n, m): sum_{i=1}^{n} i^m * m^i (mod MOD).
   Let F[i] = sum_{j=1}^{n} j^i * m^j.  Then
     F[0]      = (m^(n+1) - m) / (m-1)
     (m-1)*F[i] = n^i * m^(n+1) + sum_{t<i} C(i,t) * (-1)^(i-t) * F[t]
   which follows from (m-1)*F[i] = m^(n+1)*n^i - m + sum_{j=2}^{n} ((j-1)^i - j^i) * m^j
   after binomial expansion of (j-1)^i.  For m = 1 the answer is n(n+1)/2. */
static ll solve(ll n, int m)
{
    if (m == 1) {
        ll a = n % MOD;
        ll b = (n + 1) % MOD;
        return a * b % MOD * modpow(2, MOD - 2) % MOD;
    }

    static ll C[205][205];
    C[0][0] = 1;
    for (int i = 1; i <= m; i++) {
        C[i][0] = 1;
        for (int j = 1; j <= i; j++) {
            C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD;
        }
    }

    ll mp = modpow(m, n + 1);          /* m^(n+1) */
    ll inv = modpow(m - 1, MOD - 2);   /* (m-1)^(-1) */

    static ll F[205];
    memset(F, 0, sizeof(F));
    F[0] = ((mp - m) % MOD + MOD) % MOD * inv % MOD;

    ll np = 1;                          /* n^i */
    for (int i = 1; i <= m; i++) {
        np = np * (n % MOD) % MOD;
        ll s = np * mp % MOD;
        for (int t = 0; t < i; t++) {
            ll term = C[i][t] * F[t] % MOD;
            if (((i - t) & 1) != 0) s = (s - term + MOD) % MOD;
            else s = (s + term) % MOD;
        }
        F[i] = s * inv % MOD;
    }
    return F[m];
}

int main()
{
    ll n = 0;
    int m = 0;
    while (scanf("%lld %d", &n, &m) == 2) {
        printf("%lld\n", solve(n, m));
    }
    return 0;
}
