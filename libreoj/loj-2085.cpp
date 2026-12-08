// LOJ 2085 NOI2016 "Cycle Beauty"
// ---------------------------------------------------------------------------
// Reduction.
//   A reduced fraction x/y has a purely periodic k-ary fractional part iff
//   gcd(y, k) == 1.  (y == 1 means an integer, whose fractional part is 0
//   which is explicitly allowed; a non-integral terminating k-ary decimal is
//   not purely periodic, and after reduction that means gcd(y,k) > 1.)
//   Distinct VALUES of fractions correspond one-to-one to reduced pairs
//   (x, y) with gcd(x,y) == 1.  If some representation x/y has x <= n and
//   y <= m, the reduced form x'=x/g, y'=y/g also satisfies x' <= n, y' <= m.
//   Hence answer = #{(x,y): 1<=x<=n, 1<=y<=m, gcd(x,y)=1, gcd(y,k)=1}.
//
// Moebius.
//   [gcd(x,y)=1] = sum_{d|x, d|y} mu(d), so
//   ans = sum_{d>=1} mu(d) * floor(n/d) * #{y<=m: d|y, gcd(y,k)=1}.
//   If gcd(d,k) > 1 the inner count is 0; otherwise it equals
//   G(floor(m/d)) with G(t) = #{u<=t: gcd(u,k)=1}.
//   G is periodic mod k: G(t) = (t/k)*phi(k) + pre[t mod k].
//   ans = sum_{d=1..min(n,m)} mu(d)*[gcd(d,k)=1] * floor(n/d) * G(floor(m/d)).
//
// Prefix sums of f(d) = mu(d)*[gcd(d,k)=1] up to 1e9 via Du Jiao sieve.
//   (f * 1)(n) = sum_{d|n, gcd(d,k)=1} mu(d) = c(n), where c(n)=1 iff every
//   prime factor of n divides k, else 0 (checked case by case: if n has a
//   prime not dividing k the divisors d with gcd(d,k)=1 cancel in pairs; if
//   all primes of n divide k then only d=1 survives).  Therefore with
//   C(x) = #{t<=x: c(t)=1}:
//       S(x) = C(x) - sum_{i=2..x} S(floor(x/i)).
//   All numbers <= D whose prime factors all divide k are generated once
//   (k <= 2000 has at most four distinct primes), then C(x) is a binary
//   search.  S is memoised; the recursion only ever meets values of the
//   form floor(N/i).
//
// Complexity: pre-sieve of mu up to min(1e6, D); the final sum has
// O(sqrt(n)+sqrt(m)) merged quotient blocks, each needing two S() calls;
// each new S(x) costs O(sqrt(x)) grouped terms, total about O(D^{2/3}).
// Space: O(1e6 + (sqrt(n)+sqrt(m)) + number of k-smooth numbers).
//
// Subtask coverage (statement table): tests with n <= 1e5 are handled by the
// direct sieve; n,m up to 1e9 by Du Jiao; k in [2,2000] arbitrary (including
// non-squarefree k); no dependency on the special shapes listed for tests
// 1..21.  Samples: (2 6 10) -> 4, (23333 666666 310) -> 5089564081.
//
// No clamping anywhere; no modular inverse (no modulus involved); all
// intermediate products stay well inside signed 64-bit.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
#include <string>
#include <unordered_map>

typedef long long ll;

static const int PRECOMP_CAP = 1000000;

namespace {
ll gN, gM, gD;
int gK;
int gVlim;
std::vector<signed char> gMu;   // mu[0..gVlim]
std::vector<int> gS;            // prefix of f on [0..gVlim]
std::vector<int> gPre;          // gPre[r] for r in [0,k) : count u<=r with gcd(u,k)=1
int gPhi;
std::vector<int> gFac;          // distinct primes of k
std::vector<ll> gSmooth;        // numbers <= D whose primes all divide k
std::unordered_map<ll, ll> gMemo;

void genSmooth(int idx, ll cur) {
    gSmooth.push_back(cur);
    for (int i = idx; i < (int)gFac.size(); i++) {
        ll p = (ll)gFac[i];
        ll v = cur;
        while (v <= gD / p) {
            v *= p;
            genSmooth(i + 1, v);
        }
    }
}

ll countC(ll x) {
    return (ll)(std::upper_bound(gSmooth.begin(), gSmooth.end(), x) - gSmooth.begin());
}

ll prefixS(ll x) {
    if (x <= (ll)gVlim) return (ll)gS[(size_t)x];
    std::unordered_map<ll, ll>::iterator it = gMemo.find(x);
    if (it != gMemo.end()) return it->second;
    ll res = countC(x);
    for (ll l = 2, r; l <= x; l = r + 1) {
        r = x / (x / l);
        res -= (r - l + 1) * prefixS(x / l);
    }
    gMemo[x] = res;
    return res;
}
} // namespace

ll solve_loj2085(ll n, ll m, int k) {
    gN = n;
    gM = m;
    gK = k;
    gD = (n < m ? n : m);

    gFac.clear();
    int t = k;
    for (int p = 2; (ll)p * p <= (ll)t; p++) {
        if (t % p == 0) {
            gFac.push_back(p);
            while (t % p == 0) t /= p;
        }
    }
    if (t > 1) gFac.push_back(t);

    gPhi = k;
    for (size_t i = 0; i < gFac.size(); i++) gPhi = gPhi / gFac[i] * (gFac[i] - 1);

    // count of u in [1,r] coprime to k, for each residue r in [0,k)
    gPre.assign((size_t)k, 0);
    for (int r = 1; r < k; r++) {
        int a = r, b = k;
        while (b != 0) { int c = a % b; a = b; b = c; }
        gPre[(size_t)r] = gPre[(size_t)(r - 1)] + (a == 1 ? 1 : 0);
    }

    // enumerate k-smooth numbers up to D; the DFS order is not sorted, so sort
    gSmooth.clear();
    genSmooth(0, 1);
    std::sort(gSmooth.begin(), gSmooth.end());

    gVlim = (int)std::min<ll>((ll)PRECOMP_CAP, gD);

    // linear sieve for mu up to gVlim
    gMu.assign((size_t)gVlim + 1, 0);
    {
        std::vector<int> primes;
        std::vector<char> comp((size_t)gVlim + 1, 0);
        if (gVlim >= 1) gMu[1] = 1;
        for (int i = 2; i <= gVlim; i++) {
            if (!comp[(size_t)i]) {
                primes.push_back(i);
                gMu[(size_t)i] = -1;
            }
            for (size_t j = 0; j < primes.size(); j++) {
                int p = primes[j];
                ll v = (ll)p * (ll)i;
                if (v > (ll)gVlim) break;
                comp[(size_t)v] = 1;
                if (i % p == 0) {
                    gMu[(size_t)v] = 0;
                    break;
                }
                gMu[(size_t)v] = (signed char)(-gMu[(size_t)i]);
            }
        }
    }

    // prefix S on [0..gVlim]
    gS.assign((size_t)gVlim + 1, 0);
    {
        std::vector<char> bad((size_t)gVlim + 1, 0); // bad[i]=1 if i divisible by any prime of k
        for (size_t f = 0; f < gFac.size(); f++) {
            int p = gFac[f];
            for (ll j = p; j <= (ll)gVlim; j += p) bad[(size_t)j] = 1;
        }
        for (int i = 1; i <= gVlim; i++) {
            int add = 0;
            if (!bad[(size_t)i]) add = (int)gMu[(size_t)i];
            gS[(size_t)i] = gS[(size_t)(i - 1)] + add;
        }
    }

    gMemo.clear();
    gMemo.reserve(1u << 16);

    __int128 acc = 0;
    for (ll l = 1, r; l <= gD; l = r + 1) {
        ll a = n / l;
        ll b = m / l;
        r = gD;
        ll t1 = n / a;
        if (t1 < r) r = t1;
        ll t2 = m / b;
        if (t2 < r) r = t2;
        ll ds = prefixS(r) - prefixS(l - 1);
        ll gq = (b / (ll)k) * (ll)gPhi + (ll)gPre[(size_t)(b % (ll)k)];
        acc += (__int128)ds * (__int128)a * (__int128)gq;
    }
    return (ll)acc;
}

static void printInt128(__int128 v) {
    if (v == 0) { std::putchar('0'); return; }
    if (v < 0) { std::putchar('-'); v = -v; }
    char buf[64];
    int len = 0;
    while (v > 0) { buf[len++] = (char)('0' + (int)(v % 10)); v /= 10; }
    while (len > 0) std::putchar(buf[--len]);
}

int main() {
    ll n, m;
    int k;
    if (std::scanf("%lld %lld %d", &n, &m, &k) != 3) return 0;
    ll ans = solve_loj2085(n, m, k);
    printInt128((__int128)ans);
    std::putchar('\n');
    return 0;
}
