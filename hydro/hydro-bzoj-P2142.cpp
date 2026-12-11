/* =====================================================================
 * Hydro  bzoj#P2142  "Gifts"  (Chinese title: li wu)
 * ---------------------------------------------------------------------
 * Problem.  n gifts are handed out to m people; person i must receive
 * exactly w_i gifts.  Two ways differ iff some person receives a
 * different set of gifts.  Print the number of ways modulo P, or
 * "Impossible" when w_1+...+w_m > n.
 *
 * Reduction.  Pick the sets one person at a time:
 *      ans = C(n, w1) * C(n-w1, w2) * C(n-w1-w2, w3) * ...   (mod P)
 * because the first person's set is an arbitrary w1-subset of n gifts,
 * the second an arbitrary w2-subset of the remaining n-w1, and so on.
 *
 * The hard part is P: it is NOT prime.  The statement guarantees that
 * every prime power in P = prod p_i^c_i satisfies p_i^c_i <= 1e5.
 * Hence
 *   (1) every prime factor p_i is <= 1e5  (since p_i <= p_i^c_i),
 *   (2) we may factor P by trial division up to 1e5,
 *   (3) a table of size p_i^c_i is affordable.
 *
 * Plan.
 *   Step 1  factor P = q_1 * q_2 * ... * q_t, q_i = p_i^c_i, pairwise
 *           coprime (this is what makes CRT work at the end).
 *   Step 2  for every q_i compute the whole product of the m binomials
 *           modulo q_i  (extended Lucas / "exLucas", below).
 *   Step 3  glue the t residues together with the Chinese Remainder
 *           Theorem.  All moduli are coprime, so the CRT solution in
 *           [0, P) is unique.
 *
 * exLucas: how to get C(N,K) mod q, q = p^c, p prime.
 *   Let e = v_p(N!) - v_p(K!) - v_p((N-K)!)  (Legendre:
 *   v_p(x!) = x/p + x/p^2 + ...).  Then
 *        C(N,K) = p^e * ( U(N) / (U(K) * U(N-K)) ),
 *   where U(x) is x! with all factors p removed.  U is a unit mod q, so
 *   it is invertible and the division is meaningful modulo q.
 *   If e >= c the product is divisible by p^c, i.e. the answer is 0.
 *   U(x) is evaluated blockwise.  Over one full block of length q the
 *   product of the terms coprime to p is
 *        full = prod{ j in [1,q] : p does not divide j }  (mod q),
 *   and the pattern repeats, so with pre[i] = product of the p-free
 *   j's in [1,i]:
 *        U(x) = U(x/p) * full^(x/q) * pre[x mod q].
 *   The recursion peels one factor of p per step; it is iterated
 *   (x -> x/p) instead of recursed so that x up to 1e9 is safe.
 *
 * Complexity.  Factoring: O(sqrt(P)).  Per prime power: O(q) to build
 * pre[], then per binomial O(log_q(N) * log q) for the block products
 * plus O(q) for the modular inverse calls; m <= 5 binomials.
 * Overall about O(sqrt(P) + sum q_i + m * log N * log P), far below the
 * 500 ms limit.
 *
 * Notes on the I/O.  Only 3 + m <= 8 integers are read, so plain
 * scanf is used -- no hand written fread with a refill buffer, hence
 * the classic "refill outside the digit loop" trap cannot occur here.
 * All arithmetic that can overflow uses __int128 (a*b with a,b < 1e9
 * already reaches 1e18, and p^c * something needs care as well).
 * ===================================================================== */
#include <cstdio>
#include <vector>

typedef long long ll;
typedef __int128 lll;

/* --------------------------------------------------------------- */
/* modular arithmetic helpers                                       */
/* --------------------------------------------------------------- */

/* a * b mod m for 0 <= a,b < m, m < 2^63.  64 bit overflow is real
 * here (a,b can be ~1e9 already, and products inside fac_mod are
 * squared), therefore __int128. */
static inline ll mul_mod(ll a, ll b, ll m)
{
    return (ll)((lll)a * b % m);
}

/* a^e mod m, iterative binary powering */
static ll pow_mod(ll a, ll e, ll m)
{
    ll r = 1 % m;
    a %= m;
    if (a < 0) a += m;
    while (e > 0) {
        if (e & 1) r = mul_mod(r, a, m);
        a = mul_mod(a, a, m);
        e >>= 1;
    }
    return r;
}

/* extended Euclid; recursion depth is O(log m), never O(n) */
static ll ext_gcd(ll a, ll b, ll &x, ll &y)
{
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = ext_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

/* inverse of a modulo m, requires gcd(a,m) = 1.
 * Fermat's little theorem must NOT be used: m = p^c is composite. */
static ll inv_mod(ll a, ll m)
{
    ll x, y;
    ext_gcd(a, m, x, y);
    x %= m;
    if (x < 0) x += m;
    return x;
}

/* --------------------------------------------------------------- */
/* exLucas: C(N,K) mod q where q = p^c                              */
/* --------------------------------------------------------------- */

/* Legendre: exponent of p in x! */
static ll vp_fact(ll x, ll p)
{
    ll s = 0;
    while (x > 0) { x /= p; s += x; }
    return s;
}

/* pre[j] = product of the integers <= j that are NOT multiples of p,
 * modulo q.  q <= 1e5 is guaranteed by the statement, and the table is
 * allocated per prime power, so the memory is O(q) (<= 800 KB). */
static std::vector<ll> pre;

/* U(x) = x! with every factor p stripped, modulo q */
static ll fac_mod(ll x, ll p, ll q)
{
    ll res = 1 % q;
    ll full = pre[q];
    while (x > 0) {                       /* iterative: x -> x/p */
        res = mul_mod(res, pow_mod(full, x / q, q), q);
        res = mul_mod(res, pre[x % q], q);
        x /= p;
    }
    return res;
}

/* C(N,K) mod p^c.  c is the exponent of p in q. */
static ll binom_pp(ll N, ll K, ll p, ll c, ll q)
{
    if (K < 0 || K > N) return 0;
    if (K > N - K) K = N - K;             /* symmetry: shrink the loop */
    ll e = vp_fact(N, p) - vp_fact(K, p) - vp_fact(N - K, p);
    if (e >= c) return 0;                 /* p^c divides the binomial */
    ll num = fac_mod(N, p, q);
    ll den = mul_mod(fac_mod(K, p, q), fac_mod(N - K, p, q), q);
    ll res = mul_mod(num, inv_mod(den, q), q);
    return mul_mod(res, pow_mod(p, e, q), q);
}

/* --------------------------------------------------------------- */

int main(void)
{
    ll P;
    if (scanf("%lld", &P) != 1) return 0;

    ll n;
    int m;
    if (scanf("%lld %d", &n, &m) != 2) return 0;

    ll w[8];
    ll sum = 0;
    for (int i = 0; i < m; i++) {
        if (scanf("%lld", &w[i]) != 1) return 0;
        sum += w[i];
    }

    /* not enough gifts to satisfy every demand */
    if (sum > n) { printf("Impossible\n"); return 0; }
    /* modulus 1: every integer is 0 */
    if (P == 1) { printf("0\n"); return 0; }

    /* ---- Step 1: factor P into pairwise coprime prime powers ---- */
    ll primes[16], cs[16], qs[16];
    int t = 0;
    ll rem = P;
    for (ll p = 2; p <= rem / p; p++) {   /* p*p <= rem, no overflow */
        if (rem % p == 0) {
            ll q = 1, c = 0;
            while (rem % p == 0) { rem /= p; q *= p; c++; }
            primes[t] = p; cs[t] = c; qs[t] = q; t++;
        }
    }
    if (rem > 1) { primes[t] = rem; cs[t] = 1; qs[t] = rem; t++; }

    /* ---- Step 2 + 3: per prime power, then CRT ---- */
    ll ans = 0;      /* CRT solution modulo M */
    ll M = 1;        /* product of the moduli already merged */

    for (int i = 0; i < t; i++) {
        ll p = primes[i], q = qs[i], c = cs[i];

        /* pre[j] = product of the j' <= j that are NOT multiples of p,
         * modulo q.  pre[q] is therefore the product of one full block. */
        pre.assign((size_t)q + 1, 0);
        pre[0] = 1 % q;
        for (ll j = 1; j <= q; j++) {
            if (j % p == 0) pre[j] = pre[j - 1];
            else            pre[j] = mul_mod(pre[j - 1], j % q, q);
        }

        /* product of the m binomials modulo q */
        ll prod = 1 % q;
        ll left = n;
        for (int j = 0; j < m; j++) {
            prod = mul_mod(prod, binom_pp(left, w[j], p, c, q), q);
            left -= w[j];
        }

        /* merge: x = ans + M * ((prod - ans) * M^{-1} mod q) */
        if (i == 0) {
            ans = prod;
            M = q;
        } else {
            ll diff = (prod - ans) % q;
            if (diff < 0) diff += q;
            ll k = mul_mod(diff, inv_mod(M % q, q), q);
            ll newM = (ll)((lll)M * q);
            ans = (ll)(((lll)ans + (lll)M * k) % newM);
            M = newM;
        }
    }

    printf("%lld\n", ans % P);
    return 0;
}
