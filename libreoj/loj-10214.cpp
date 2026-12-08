// ===========================================================================
// LibreOJ #10214  "Yi Ben Tong 6.4 Example 6" Calculator  (original: SDOI 2011)
// ---------------------------------------------------------------------------
// displayId = 10214 = API id 10214 (checked via api/problem/getProblem meta);
// type = Traditional, checker = lines / caseSensitive, NO fileIo,
// subtasks = null (single group, all-or-nothing), samples = 2.
// Limits: 1000 ms / 512 MiB.   Data: 1 <= y,z,p <= 1e9, 1 <= T <= 10, p PRIME.
// ===========================================================================
//
// ---------------------------- DERIVATION -----------------------------------
// K = 1 : compute y^z mod p.
//   Binary (square-and-multiply) exponentiation. Each step multiplies two
//   residues < p <= 1e9, so every intermediate product is < 1e18 < 2^63-1:
//   no overflow, no UB. Cost O(log z) multiplications.
//
// K = 2 : minimal non-negative x with  x*y == z (mod p).
//   This one is solved WITHOUT using the primality of p, by the standard
//   linear-congruence reduction:
//     Let g = gcd(y, p). The map x -> x*y mod p takes values in the subgroup
//     g*Z_p, therefore the equation is solvable iff g | z   (necessary).
//     Sufficiency: divide y,z,p by g. Then y' = y/g, z' = z/g, p' = p/g and
//     gcd(y',p') = 1, so y' is invertible mod p' and
//         x == z' * inv(y')  (mod p').
//     Every solution is exactly this residue class mod p', hence the minimal
//     non-negative representative is that residue in [0, p'-1].
//   Degenerate case p' = 1 (this happens only when g = p, i.e. p | y and p | z,
//   which for the given ranges means y = z = p): the congruence is 0 == 0, every
//   x works, so the answer is 0.
//   Inverse is obtained by the extended Euclidean algorithm; when gcd is 1 the
//   Bezout coefficient is a true inverse, so no Fermat trick and no assumption
//   that p is prime is used here (see rule "composite modulus: never invert").
//
// K = 3 : minimal x >= 0 with y^x == z (mod p), p prime (guaranteed).
//   Let a = y mod p, b = z mod p. Three cases:
//     (i)   b == 1: x = 0 gives a^0 = 1, and 0 is minimal, so the answer is 0.
//     (ii)  b != 1 and a == 0 (i.e. p | y): x = 0 is excluded by b != 1; for
//           every x >= 1 we have a^x = 0, so the answer is 1 when b == 0 and
//           the equation is unsolvable otherwise.
//     (iii) a in [1, p-1] and b in [1, p-1]. Since p is prime, gcd(a,p) = 1
//           and a is invertible. Use baby-step giant-step:
//             m = ceil(sqrt(p)), write x = i*m + j with 0 <= j < m.
//             a^(i*m+j) == b  <=>  a^j == b * (a^(-m))^i   (mod p).
//           Baby steps: store a^j for j = 0..m-1 in a sorted table keeping the
//           SMALLEST j for each value (a^j may repeat once j exceeds ord(a)).
//           Giant steps: cur = b; after each i, cur = cur * a^(-m) mod p.
//           i increases => x = i*m + j increases, so the FIRST i that yields a
//           hit, together with the smallest j of that hit, is the minimum x.
//           Completeness: the multiplicative order of a divides p-1, so if a
//           solution exists the smallest one is < p-1 <= m*m + m - 1; scanning
//           i = 0..m therefore never misses it.
//   All products in the exponentiation/BSGS are < 1e9 * 1e9 = 1e18 < 2^63-1.
//
// Complexity: O(log z) per K=1 query, O(log p) per K=2 query,
//             O(sqrt(p) log p) time / O(sqrt(p)) memory per K=3 query;
//             T <= 10 so the worst case is ~10 * 31623 * 15 operations.
// No shift with a possibly large count, no floating point output, no silent
// clamping anywhere in this file.
// ===========================================================================

#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>

typedef long long ll;

// ---- a*b mod m without overflow: both factors are < 1e9 here ----
static inline ll mulmod(ll a, ll b, ll m) { return a * b % m; }

// ---- a^b mod m, m >= 2, b >= 0 ----
static ll pw(ll a, ll b, ll m) {
    a %= m;
    ll r = 1 % m;
    while (b > 0) {
        if (b & 1) r = mulmod(r, a, m);
        a = mulmod(a, a, m);
        b >>= 1;          // shift count is small by construction (b <= 1e9)
    }
    return r;
}

// ---- extended gcd: returns gcd(a,b), and sets x,y with a*x + b*y = gcd ----
static ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = (a >= 0 ? 1 : -1); y = 0; return a >= 0 ? a : -a; }
    ll x1, y1;
    ll g = exgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

// ---- modular inverse of a modulo m; caller guarantees gcd(a,m) = 1, m >= 2 ----
static ll inv_mod(ll a, ll m) {
    ll x, y;
    ll g = exgcd(a, m, x, y);
    if (g != 1) return -1;              // cannot happen for the calls below
    x %= m;
    if (x < 0) x += m;
    return x;
}

static ll gcd_ll(ll a, ll b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}

// =========================== TASK 1 =======================================
// y^z mod p
static ll task1(ll y, ll z, ll p) {
    return pw(y, z, p);
}

// =========================== TASK 2 =======================================
// minimal non-negative x with x*y == z (mod p); returns 0/1 in *ok.
static ll task2(ll y, ll z, ll p, int *ok) {
    ll g = gcd_ll(y, p);
    if (z % g != 0) { *ok = 0; return 0; }        // solvable iff g | z
    ll yp = y / g, zp = z / g, pp = p / g;
    if (pp == 1) { *ok = 1; return 0; }          // every x works, minimal is 0
    ll a = yp % pp;
    ll iv = inv_mod(a, pp);                      // gcd(yp,pp) = 1 by construction
    ll x = mulmod(zp % pp, iv, pp);
    *ok = 1;
    return x;
}

// =========================== TASK 3 =======================================
// minimal x >= 0 with y^x == z (mod p), p prime; returns 0/1 in *ok.
static ll task3(ll y, ll z, ll p, int *ok) {
    ll a = y % p, b = z % p;
    if (b == 1) { *ok = 1; return 0; }           // x = 0 always works and is minimal
    if (a == 0) {                                // p | y : a^x = 0 for every x >= 1
        if (b == 0) { *ok = 1; return 1; }       // x = 0 was excluded by b != 1
        *ok = 0; return 0;
    }
    // now gcd(a,p) = 1 (p prime, 1 <= a <= p-1)
    ll m = (ll)std::sqrt((double)p);
    if (m < 1) m = 1;
    while (m * m < p) ++m;                       // guard the double rounding
    while (m > 1 && (m - 1) * (m - 1) >= p) --m;

    // baby steps: a^j mod p -> smallest j
    std::vector<std::pair<ll, int> > baby;
    baby.reserve((size_t)m);
    ll v = 1 % p;
    for (ll j = 0; j < m; ++j) {
        baby.push_back(std::make_pair(v, (int)j));
        v = mulmod(v, a, p);
    }
    std::sort(baby.begin(), baby.end());         // (value, j) ascending: first == smallest j

    ll step = inv_mod(pw(a, m, p), p);           // a^(-m) mod p
    ll cur = b;
    for (ll i = 0; i <= m; ++i) {
        std::pair<ll, int> key = std::make_pair(cur, -1);
        std::vector<std::pair<ll, int> >::iterator it =
            std::lower_bound(baby.begin(), baby.end(), key);
        if (it != baby.end() && it->first == cur) {
            *ok = 1;
            return i * m + (ll)it->second;       // first hit in i => minimum x
        }
        cur = mulmod(cur, step, p);
    }
    *ok = 0;
    return 0;
}

int main() {
    ll T, K;
    if (scanf("%lld %lld", &T, &K) != 2) return 0;
    for (ll t = 0; t < T; ++t) {
        ll y, z, p;
        if (scanf("%lld %lld %lld", &y, &z, &p) != 3) break;
        if (K == 1) {
            printf("%lld\n", task1(y, z, p));
        } else if (K == 2) {
            int ok = 0;
            ll x = task2(y, z, p, &ok);
            if (ok) printf("%lld\n", x);
            else printf("Orz, I cannot find x!\n");
        } else {
            int ok = 0;
            ll x = task3(y, z, p, &ok);
            if (ok) printf("%lld\n", x);
            else printf("Orz, I cannot find x!\n");
        }
    }
    return 0;
}
