#include <cstdio>
#include <vector>

typedef long long ll;
static const ll MOD = 998244353;
static const ll PHI = MOD - 1; /* Fermat: 2^e mod MOD depends on e mod PHI */

static ll mpow(ll b, ll e) { /* b^e mod MOD */
    ll r = 1 % MOD; b %= MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}
static ll pw2(ll e, ll m) { /* 2^e mod m, e >= 0 */
    ll r = 1 % m, b = 2 % m;
    while (e > 0) { if (e & 1) r = r * b % m; b = b * b % m; e >>= 1; }
    return r;
}
static inline ll norm(ll x, ll m) { x %= m; if (x < 0) x += m; return x; }

/*
  Model: the bracket is the full binary tree with 2^n leaves (n rounds).
  Winner of a match = |a-b|; the winner's defeat-tree is the fixed binomial
  tree T(n): root with children T(0),T(1),...,T(n-1); value(root) =
  weight(root) - sum value(children), so sign = + on odd levels, - on even
  levels (root = level 1).  Fill weights 2^(2^n-1) .. 2^0 descending: always
  put the current weight on an available level-even node if one exists (it
  gets a minus sign); otherwise on the available odd-level node with the most
  children.  That greedy gives min.  Its sign pattern has the closed form
  used below: +2^(2^n-1), then one minus-run of length n, then for
  k = n-2 .. 1 exactly 2^(n-k-2) blocks of [one +, k minuses], then a final
  plus-run of length 2^(n-2).  Each [one +, k minuses] block on exponents
  starting at e contributes 2^(e-1) - (2^(e-2)+...+2^(e-k)) = 2^(e-k-1).
*/
int main() {
    long long n;
    if (scanf("%lld", &n) != 1) return 0;
    if (n == 1) { printf("1\n"); return 0; }

    int N = (int)n;
    /* batch inverses of d[S] = 2^S - 1 for S = 1..n-1 */
    std::vector<ll> d(N + 2), pref(N + 2), invd(N + 2);
    d[1] = 1; /* 2^1-1 */
    ll p2 = 2;
    for (int S = 2; S <= N; ++S) { p2 = p2 * 2 % MOD; d[S] = (p2 - 1 + MOD) % MOD; }
    int top = N - 1;
    pref[1] = d[1];
    for (int S = 2; S <= top; ++S) pref[S] = pref[S - 1] * d[S] % MOD;
    ll ip = mpow(pref[top], MOD - 2);
    for (int S = top; S >= 1; --S) {
        invd[S] = ip * (S > 1 ? pref[S - 1] : 1) % MOD;
        ip = ip * d[S] % MOD;
    }

    ll E = norm(pw2(n, PHI) - 1, PHI);      /* 2^n - 1 mod (MOD-1) */
    ll ans = pw2(E, MOD);                   /* + 2^(2^n-1) */
    E = norm(E - 1, PHI);

    {   /* one minus-run of length n : sum_{i=0}^{n-1} 2^(E-i) = 2^(E+1)-2^(E-n+1) */
        ll hi = pw2(norm(E + 1, PHI), MOD);
        ll lo = pw2(norm(E - n + 1, PHI), MOD);
        ans = norm(ans - hi + lo, MOD);
        E = norm(E - n, PHI);
    }
    for (long long k = n - 2; k >= 1; --k) {
        ll S = k + 1;
        ll m = pw2(n - k - 2, PHI);                 /* 2^(n-k-2) mod PHI */
        ll mS = (m % PHI) * (S % PHI) % PHI;
        ll mm1 = norm(m - 1, PHI);
        /* block = sum_{t=0}^{m-1} 2^(E-k-t*S) = 2^(E-k-(m-1)S) * (2^(mS)-1)/(2^S-1) */
        ll B = norm(E - k % PHI - mm1 * (S % PHI) % PHI, PHI);
        ll term = pw2(B, MOD) * norm(pw2(mS, MOD) - 1, MOD) % MOD * invd[S] % MOD;
        ans = (ans + term) % MOD;
        E = norm(E - mS, PHI);
    }
    {   /* final plus-run of length T = 2^(n-2) : 2^(E-T+1) * (2^T - 1) */
        ll T = pw2(n - 2, PHI);
        ll B = norm(E - T + 1, PHI);
        ll term = pw2(B, MOD) * norm(pw2(T, MOD) - 1, MOD) % MOD;
        ans = (ans + term) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
