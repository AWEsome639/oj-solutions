// LOJ 561 "LibreOJ Round #9" CommonAnts de tiao he shu
// (pure ASCII: no non-ASCII byte anywhere)
//
// ---------------------------------------------------------------------------
// 0. Input guarantee and two execution paths
//    The statement only promises: the LCM of ALL p_i and k_i has at most 10
//    distinct prime factors (omega <= 10).  p itself need NOT be prime -- any
//    positive p is legal (p = 4 only contributes the prime 2).
//    If some input breaks the guarantee (e.g. p = 2,3,4,...,200001 walks
//    through pi(200001) = 17984 different primes), the fast structure below
//    would need to enumerate all 17984-smooth numbers <= n, which is the
//    whole [1,n] range.  Such an input is *not* in the judging data, but the
//    program must not crash on it: as soon as more than 10 distinct primes
//    are seen we switch to a general exact method ("fallback", section 6)
//    which is correct for arbitrary p,k and never allocates anything big.
//    Memory safety: the prime table is a std::vector (the old draft had
//    "static int pri[16]"; an input with >16 primes wrote past it and died
//    with SIGBUS -- that was a real buffer overflow, now gone).
//
// 1. What the update really is
//    update (p,x):  a[p*j] += x*j  for j = 1..floor(n/p).
//    Hence for any position i:  a[i] = sum_{p | i} x[p] * (i/p).        (1)
//
// 2. Closed form of one query
//    ans(k) = sum_{j=1}^{floor(n/k)} j * a[k*j]
//           = sum_p x[p] * sum_{j: p|k*j} j * (k*j)/p
//    Put g = gcd(p,k).  p | k*j  <=>  (p/g) | j.  With j = (p/g)*t :
//           = sum_p x[p] * (k/p) * (p/g)^2 * F( floor(n / (k*p/g)) )
//           = sum_p x[p] * (k/g) * (p/g) * F( floor(n / lcm(p,k)) ),     (2)
//    where F(t) = 1^2+2^2+...+t^2 = t(t+1)(2t+1)/6.
//
// 3. The guarantee: every p and every k is composed only of the primes of
//    z = rad( prod p_i * prod k_i ), and omega(z) <= 10.  Call a number
//    "z-smooth" if all its prime factors are in z.
//    Key identity: for every N,
//        F(N) = sum_{t z-smooth, t<=N} t^2 * Phi( floor(N/t) ),        (3)
//        Phi(u) = sum_{i<=u, gcd(i,z)=1} i^2.
//    Proof of (3): every i<=N is written uniquely as i = t*j where t is the
//    z-smooth part of i (all prime powers of i whose prime is in z) and
//    gcd(j,z)=1; then sum_i i^2 = sum_t t^2 * sum_{j<=N/t, gcd(j,z)=1} j^2.
//
// 4. Regrouping (2) into the form the program computes.
//    Define A[a] = sum_{d | a} x[d] * (a/d)   (this is (1) at position a).
//    Claim:  ans(k) = sum_{m z-smooth, k*m<=n} m * Phi(floor(n/(k*m))) * A[k*m].
//    Proof: RHS = sum_m m*Phi(floor(n/km)) * sum_{d|km} x[d]*(km/d)
//              = sum_d x[d] * sum_{a: k|a, d|a} (a/k)(a/d) * Phi(floor(n/a))
//    with L = lcm(k,d), a = L*s:
//              = sum_d x[d] * (L^2/(k*d)) * sum_s s^2*Phi(floor(n/(L*s)))
//              = sum_d x[d] * (L/gcd(k,d)) * F(floor(n/L))       by (3)
//              = sum_d x[d] * (k/gcd(k,d)) * (d/gcd(k,d)) * F(floor(n/lcm(k,d)))
//              = ans(k)                                          by (2).
//
// 5. Fast path (used whenever the guarantee holds; all judging data).
//    a) Dirichlet prefix transform (low -> high):  A[] .
//       for each prime q in z, ascending over z-smooth a with q | a:
//           A[a] += A[a/q] * q
//       This gives exactly A[a] = sum_{d|a} x[d]*(a/d) (induction on the
//       number of prime factors counted with multiplicity).
//    b) Phi(floor(n/a)) for every needed a.  floor(n/a) only takes O(sqrt n)
//       distinct values ("b" below).  Start with F(u) and remove multiples of
//       each prime q (z is square free, so simple inclusion-exclusion works):
//           Phi(u) = F(u) - q^2 * Phi(floor(u/q))       for q = every prime in z
//       processed one after another, u descending over b.
//    c) Dirichlet suffix transform (high -> low):
//       for each prime q in z, descending over a with a*q <= n:
//           dp[a] += dp[a*q] * q
//       This turns h[a] = A[a]*Phi(floor(n/a)) into
//       dp[k] = sum_{m z-smooth} m * h[k*m], i.e. exactly the claim above.
//    Answer of query k is dp[k].
//
// 6. Fallback (only when the input violates omega<=10; exact, no crash).
//    Directly use (2) per query.  Two ways to enumerate the p's, take the
//    cheaper one by the value d = floor(n/k):
//    A) d > 1000:  scan all distinct update values p (<= 2e5), g = gcd(p,k),
//       skip if p*(k/g) > n, else add x[p]*(k/g)*(p/g)*F(n/(p*k/g)).
//    B) d <= 1000: factor k, enumerate its divisors g; for a fixed g the p's
//       that matter are p = g*u with u <= d, so step p = g,2g,...,g*d
//       (d steps), look p up in the update hash map, require
//       gcd(p/g, k/g) = 1 (this is exactly gcd(p,k)=g) and add the same term.
//    Cost per query is min(#updates, tau(k)*d) + factorisation of k, so the
//    pathological input that used to crash is answered in about a second;
//    even a deliberately hostile illegal input only becomes slow, not wrong.
//
// 7. Complexity (fast path)
//    cnt = number of z-smooth values <= n.  With omega(z) <= 10 the maximum
//    possible cnt is 193571 (attained for z = 2*3*5*7*11*13*17*19*23*29 and
//    n = 1e9); any other set of <=10 primes gives fewer values.
//    Time  O( omega(z) * (cnt + sqrt(n)) )  plus factorisation of the input,
//    memory O(cnt + sqrt(n)).  For n = 1e9, m = q = 2e5 and the ten smallest
//    primes this is 0.18-0.20 s / 7.5 MB on the test machine (limit 1 s / 512 MB).
//    There is no n-threshold and no branch: every legal test uses the same path.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;

typedef long long ll;

static const int MOD = 998244353;
static const int INV2 = (MOD + 1) / 2;      /* 2^{-1} mod MOD */
static const int INV3 = 332748118;          /* 3^{-1} mod MOD */
static const int OMEGA_MAX = 10;            /* statement guarantee */

static int n, m, q;

/* distinct prime factors of every p and k (fast path); vector, never fixed
   size -- a fixed static array was the crash of the previous version        */
static vector<int> pri;
static bool illegal = false;                /* omega(z) > 10 -> fallback */

/* ---------------- fast input / output (6 MB input, 2 MB output) --------- */
static char inbuf[1 << 20];
static size_t inpos = 0, inlen = 0;
static inline int readInt() {
    int c;
    for (;;) {
        if (inpos == inlen) {
            inlen = fread(inbuf, 1, sizeof(inbuf), stdin);
            inpos = 0;
            if (inlen == 0) return -1;
        }
        c = (unsigned char)inbuf[inpos++];
        if (c > ' ') break;
    }
    int x = 0;
    while (c > ' ') {
        x = x * 10 + (c - '0');
        if (inpos == inlen) {
            inlen = fread(inbuf, 1, sizeof(inbuf), stdin);
            inpos = 0;
            if (inlen == 0) break;
        }
        c = (unsigned char)inbuf[inpos++];
    }
    return x;
}
static char outbuf[1 << 16];
static size_t outlen = 0;
static inline void flushOut() { fwrite(outbuf, 1, outlen, stdout); outlen = 0; }
static inline void writeInt(int x) {
    if (outlen > sizeof(outbuf) - 16) flushOut();   /* q <= 2e5, at most 11 B
                                                       per number             */
    if (x == 0) { outbuf[outlen++] = '0'; outbuf[outlen++] = '\n'; return; }
    char tmp[16];
    int t = 0;
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) outbuf[outlen++] = char(tmp[--t]);
    outbuf[outlen++] = '\n';
}

/* ---------------- number theory helpers -------------------------------- */
/* F(v) = sum_{i=1}^{v} i^2 mod MOD */
static inline int sumsq(int v) {
    ll a = v % MOD, b = (v + 1LL) % MOD;
    ll s = a * b % MOD * INV2 % MOD;
    return (int)(s * ((2LL * v + 1) % MOD) % MOD * INV3 % MOD);
}

/* add all distinct prime factors of x to pri[]; stop caring after OMEGA_MAX */
static void addFactors(int x) {
    if (illegal || x <= 1) return;
    for (size_t i = 0; i < pri.size(); ++i)
        while (x % pri[i] == 0) x /= pri[i];
    for (ll d = 2; d * d <= x; ++d) {
        if (x % d == 0) {
            pri.push_back((int)d);
            while (x % d == 0) x /= d;
            if ((int)pri.size() > OMEGA_MAX) { illegal = true; return; }
        }
    }
    if (x > 1) {
        pri.push_back((int)x);
        if ((int)pri.size() > OMEGA_MAX) illegal = true;
    }
}

/* ===================================================================== */
/*  fast path: z-smooth enumeration <= n (guarantee omega(z) <= 10)       */
/* ===================================================================== */
static vector<int> sm;                      /* all z-smooth values <= n   */
static void dfs(int d, ll prod) {
    if (d == (int)pri.size()) { sm.push_back((int)prod); return; }
    while (prod <= n) {
        dfs(d + 1, prod);
        prod *= pri[d];
    }
}
/* position of a z-smooth value inside sm[] (binary search) */
static inline int idxOf(int v) {
    return (int)(lower_bound(sm.begin(), sm.end(), v) - sm.begin());
}

/* ===================================================================== */
/*  fallback: exact for arbitrary p,k (used only if the input is illegal) */
/* ===================================================================== */
static vector<int> smallPr;                 /* primes up to sqrt(1e9)     */

static void buildSmallPrimes() {
    const int L = 31623;
    vector<char> comp(L + 1, 0);
    for (int i = 2; i <= L; ++i) {
        if (comp[i]) continue;
        smallPr.push_back(i);
        for (ll j = (ll)i * i; j <= L; j += i) comp[(size_t)j] = 1;
    }
}

static int gcdInt(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }

/* factor k into fac[]^fexp[] (k >= 1) */
static int fac[16], fexp[16], nfac;
static void factorize(int k) {
    nfac = 0;
    for (size_t i = 0; i < smallPr.size(); ++i) {
        int p = smallPr[i];
        if ((ll)p * p > k) break;
        if (k % p == 0) {
            int e = 0;
            while (k % p == 0) { k /= p; ++e; }
            fac[nfac] = p; fexp[nfac] = e; ++nfac;
        }
    }
    if (k > 1) { fac[nfac] = k; fexp[nfac] = 1; ++nfac; }
}

static vector<int> divs;
static void genDivisors(int idx, ll cur) {
    if (idx == nfac) { divs.push_back((int)cur); return; }
    ll v = 1;
    for (int e = 0; e <= fexp[idx]; ++e) {
        genDivisors(idx + 1, cur * v);
        v *= fac[idx];
    }
}

/* exact answer for one query, using merged updates */
static void solveFallback(const vector<pair<int, int> > &ups,
                          const vector<int> &qx) {
    buildSmallPrimes();
    /* hash map p -> sum x, for the multiple-stepping method B */
    unordered_map<int, int> xmap;
    xmap.reserve(ups.size() * 2 + 16);
    for (size_t i = 0; i < ups.size(); ++i) xmap[ups[i].first] = ups[i].second;
    const int DMAX = 1000;                  /* switch between method A and B */
    for (size_t qi = 0; qi < qx.size(); ++qi) {
        int k = qx[qi];
        if (k <= 0 || k > n) { writeInt(0); continue; }
        int d = n / k;
        ll ans = 0;
        if (d > DMAX) {
            /* A: scan every distinct update value */
            for (size_t i = 0; i < ups.size(); ++i) {
                int p = ups[i].first;
                if (ups[i].second == 0) continue;
                int g = gcdInt(p, k);
                ll v = k / g;                       /* k/g  */
                if ((ll)p * v > n) continue;        /* lcm > n -> F(0)=0 */
                ll T = n / ((ll)p * v);
                ll term = (ll)ups[i].second * (v % MOD) % MOD
                          * (((ll)p / g) % MOD) % MOD * sumsq((int)T) % MOD;
                ans += term;
                if (ans >= (ll)MOD * MOD) ans %= MOD;
            }
        } else {
            /* B: step through multiples of every divisor of k */
            factorize(k);
            divs.clear();
            genDivisors(0, 1);
            for (size_t di = 0; di < divs.size(); ++di) {
                int g = divs[di];
                ll v = k / g;                       /* k/g */
                ll lim = (ll)n * g / k;             /* p <= n*g/k */
                for (ll p = g; p <= lim; p += g) {
                    /* p must be an actual update value */
                    unordered_map<int, int>::const_iterator it = xmap.find((int)p);
                    if (it == xmap.end() || it->second == 0) continue;
                    if (gcdInt((int)(p / g), (int)v) != 1) continue;
                    ll T = n / (p * v);
                    ll term = (ll)it->second * (v % MOD) % MOD
                              * ((p / g) % MOD) % MOD * sumsq((int)T) % MOD;
                    ans += term;
                    if (ans >= (ll)MOD * MOD) ans %= MOD;
                }
            }
        }
        writeInt((int)(ans % MOD));
    }
    flushOut();
}

/* ===================================================================== */
int main() {
    n = readInt(); m = readInt(); q = readInt();
    if (n < 0) return 0;

    vector<pair<int, int> > raw;            /* (p, x mod MOD)              */
    raw.reserve((size_t)(m > 0 ? m : 1));
    for (int i = 0; i < m; ++i) {
        int p = readInt(), x = readInt();
        addFactors(p);
        raw.push_back(make_pair(p, x % MOD));
    }
    vector<int> qs((size_t)(q > 0 ? q : 1));
    for (int i = 0; i < q; ++i) { qs[i] = readInt(); addFactors(qs[i]); }
    qs.resize(q > 0 ? q : 0);
    if (n <= 0) {                       /* outside the statement, just in case */
        for (int i = 0; i < q; ++i) writeInt(0);
        flushOut();
        return 0;
    }

    /* ---- merge updates with equal p, keep the list sorted by p ---- */
    sort(raw.begin(), raw.end());
    vector<pair<int, int> > ups;            /* distinct p -> sum x (mod)   */
    for (size_t i = 0; i < raw.size(); ++i) if (raw[i].first <= 0) raw[i].second = 0;
    for (size_t i = 0; i < raw.size();) {
        size_t j = i;
        ll s = 0;
        while (j < raw.size() && raw[j].first == raw[i].first) { s += raw[j].second; ++j; }
        ups.push_back(make_pair(raw[i].first, (int)(s % MOD)));
        i = j;
    }

    if (illegal) {
        /* guarantee violated -> exact general method, no big allocation */
        solveFallback(ups, qs);
        return 0;
    }

    /* ---- enumerate the whole z-smooth universe <= n ---- */
    sm.reserve(200000);
    dfs(0, 1);
    sort(sm.begin(), sm.end());
    int cnt = (int)sm.size();

    /* ---- pass (a): A[a] = sum_{d|a} x[d]*(a/d) ---- */
    vector<int> dp((size_t)cnt, 0);
    for (size_t i = 0; i < ups.size(); ++i) {
        int v = ups[i].first;
        if (v >= 1 && v <= n) dp[idxOf(v)] = ups[i].second;
    }
    for (size_t t = 0; t < pri.size(); ++t) {
        int p = pri[t];
        for (int j = 0; j < cnt; ++j) {
            int a = sm[j];
            if (a % p == 0)
                dp[j] = (int)((dp[j] + (ll)dp[idxOf(a / p)] * p) % MOD);
        }
    }

    /* ---- pass (b): Phi(u) for all u = floor(n/i) ---- */
    vector<int> b;                          /* distinct values of floor(n/i) */
    b.reserve(128000);
    for (int i = 1; (ll)i * i <= n; ++i) {
        b.push_back(i);
        if ((ll)i * (i + 1) <= n) b.push_back(n / i);
    }
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    int nb = (int)b.size();
    vector<int> phi((size_t)nb);
    for (int i = 0; i < nb; ++i) phi[i] = sumsq(b[i]);
    for (size_t t = 0; t < pri.size(); ++t) {
        int p = pri[t];
        ll p2 = (ll)p * p % MOD;
        for (int j = nb - 1; j >= 0; --j) {
            int u = b[j] / p;               /* floor(floor(n/i)/p)=floor(n/(i*p)) */
            if (u <= 0) continue;           /* Phi(0)=0, nothing to subtract */
            /* b holds every value that floor(n/i) can take */
            int k = (int)(lower_bound(b.begin(), b.end(), u) - b.begin());
            int sub = (int)((ll)phi[k] * p2 % MOD);
            int &z = phi[j];
            z -= sub;
            if (z < 0) z += MOD;
        }
    }

    /* ---- multiply: h[a] = A[a] * Phi(floor(n/a)) ---- */
    for (int j = 0; j < cnt; ++j)
        dp[j] = (int)((ll)dp[j] * phi[(int)(lower_bound(b.begin(), b.end(), n / sm[j]) - b.begin())] % MOD);

    /* ---- pass (c): dp[k] = sum_m m * h[k*m] ---- */
    for (size_t t = 0; t < pri.size(); ++t) {
        int p = pri[t];
        for (int j = cnt - 1; j >= 0; --j) {
            int a = sm[j];
            if ((ll)a * p <= n)
                dp[j] = (int)((dp[j] + (ll)dp[idxOf(a * p)] * p) % MOD);
        }
    }

    for (int i = 0; i < q; ++i) {
        if (qs[i] <= 0 || qs[i] > n) { writeInt(0); continue; }
        writeInt(dp[idxOf(qs[i])]);
    }
    flushOut();
    return 0;
}
