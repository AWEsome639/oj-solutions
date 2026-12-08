// LOJ 572 "Misaka Network and Summation"
// ans = sum_{i,j<=N} f(gcd(i,j))^k mod 2^32, f(x) = 2nd largest prime factor
//       of x counting multiplicity; f(1)=0, f(p)=1.
//
// 1) Group by gcd:  #{(i,j)<=n : gcd=T} = sum_{d} mu(d) * floor(n/(Td))^2, hence
//        ans = sum_{T} floor(n/T)^2 * G(T),   G = (f^k) * mu.
// 2) Let S(x) = sum_{T<=x} G(T).  Since G*1 = f^k,
//        S(x) = sum_{i<=x} f(i)^k - sum_{d=2}^{x} S(floor(x/d))     (Du Jiao)
// 3) Let F(x) = sum_{i<=x} f(i)^k.  Min_25 style recursion (the "Sanrd" trick):
//    enumerate m's smallest prime factor p = pri[k] with exponent a, recurse on
//    the cofactor with k+1; the base case counts primes q >= pri[j-1], which is
//    exactly the second largest prime factor of m when m is prime, and when the
//    cofactor is prime the answer is the parent prime itself (kpow[j-1]).
//    Primes carry f=1, so F(x) = solve(x,1) + pi(x).
// Complexity: O(n^{3/4}/log n) time, O(n^{2/3}) memory.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>

typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long i64;

static u32 powmod(u32 b, u64 e) {
    u32 r = 1u;
    while (e) { if (e & 1u) r = (u32)((u64)r * b); b = (u32)((u64)b * b); e >>= 1; }
    return r;
}

static i64 N; static u64 K;
static int B;                       // small sieve bound
static int* spf;                    // smallest prime factor
static int* f2;                     // f(i)
static u32* Fpref;                  // prefix sums of f(i)^k
static u32* Spref;                  // prefix sums of G
static int cnt; static int* pri;    // primes <= sqrt(N), 1-based
static u32* kpow;                   // pri[i]^K mod 2^32, kpow[0] = 0
static i64 sq; static int m;
static i64* w; static u32* g; static int* id1; static int* id2;
static u32* visF; static u32* Fval;
static u32* visS; static u32* Sval;

static inline int idof(i64 x) { return (x <= sq) ? id1[x] : id2[N / x]; }

// sum over m <= n with min prime factor >= pri[j] of (2nd largest prime factor of
// m*pri[j-1])^k ; the extra copy of pri[j-1] is what makes the base case work.
static u32 solveF(i64 n, int j) {
    if (n <= 1) return 0u;
    u32 ret = kpow[j - 1] * (g[idof(n)] - (u32)(j - 2));
    for (int k = j; k <= cnt; k++) {
        i64 p = pri[k];
        if (p > n / p) break;                  // p*p > n
        for (i64 P = p; P <= n / p; P *= p) ret += solveF(n / P, k + 1);
    }
    return ret;
}

static u32 Fprefix(i64 x) {
    if (x <= 0) return 0u;
    if (x <= B) return Fpref[x];
    int idx = idof(x);
    if (visF[idx]) return Fval[idx];
    visF[idx] = 1u;
    Fval[idx] = solveF(x, 1) + g[idx];        // + pi(x) for the primes (f = 1)
    return Fval[idx];
}

static u32 SS(i64 x) {
    if (x <= 0) return 0u;
    if (x <= B) return Spref[x];
    int idx = idof(x);
    if (visS[idx]) return Sval[idx];
    visS[idx] = 1u;
    u32 ret = Fprefix(x);
    for (i64 l = 2, r; l <= x; l = r + 1) {
        i64 v = x / l; r = x / v;
        ret -= (u32)(u64)(r - l + 1) * SS(v);
    }
    Sval[idx] = ret;
    return ret;
}

int main() {
    if (scanf("%lld %llu", &N, &K) != 2) return 0;
    i64 cap = 2000000;
    B = (int)((N < cap) ? N : cap);
    spf = (int*)calloc((size_t)B + 2, sizeof(int));
    f2 = (int*)calloc((size_t)B + 2, sizeof(int));
    int* pbuf = (int*)malloc(sizeof(int) * ((size_t)B / 2 + 10));
    int pc = 0;
    for (int i = 2; i <= B; i++) {
        if (spf[i] == 0) { spf[i] = i; pbuf[pc++] = i; }
        for (int t = 0; t < pc; t++) {
            i64 v = (i64)pbuf[t] * i; if (v > B) break;
            spf[v] = pbuf[t];
            if (pbuf[t] == spf[i]) break;
        }
    }
    u32* pwv = (u32*)calloc((size_t)B + 2, sizeof(u32));
    for (int t = 0; t < pc; t++) pwv[pbuf[t]] = powmod((u32)pbuf[t], K);
    f2[1] = 0;
    u32* Fv = (u32*)calloc((size_t)B + 2, sizeof(u32));
    for (int i = 1; i <= B; i++) { if (i >= 2) { int p = spf[i], mm = i / p; f2[i] = (mm == 1) ? 1 : (spf[mm] == mm ? p : f2[mm]); } int v = f2[i]; Fv[i] = (v <= 1) ? (u32)v : pwv[v]; }
    u32* Gv = (u32*)calloc((size_t)B + 2, sizeof(u32));
    memcpy(Gv, Fv, ((size_t)B + 1) * sizeof(u32));
    for (int d = 1; d <= B; d++) { u32 gd = Gv[d]; if (gd) for (int x = d + d; x <= B; x += d) Gv[x] -= gd; }
    Fpref = (u32*)calloc((size_t)B + 2, sizeof(u32));
    Spref = (u32*)calloc((size_t)B + 2, sizeof(u32));
    { u32 a = 0; for (int i = 0; i <= B; i++) { a += Fv[i]; Fpref[i] = a; } }
    { u32 a = 0; for (int i = 0; i <= B; i++) { a += Gv[i]; Spref[i] = a; } }
    free(Fv); free(Gv); free(pwv); free(pbuf);

    sq = (i64)sqrt((double)N);
    while ((sq + 1) * (sq + 1) <= N) sq++;
    while (sq * sq > N) sq--;
    pri = (int*)malloc(sizeof(int) * ((size_t)sq + 4));
    cnt = 0;
    {   /* standalone sieve up to sq: independent of the small-sieve bound B */
        unsigned char* comp = (unsigned char*)calloc((size_t)sq + 2, 1);
        for (i64 i = 2; i <= sq; i++) {
            if (!comp[i]) { pri[++cnt] = (int)i; for (i64 j = i * i; j <= sq; j += i) comp[j] = 1; }
        }
        free(comp);
    }
    kpow = (u32*)calloc((size_t)cnt + 4, sizeof(u32));
    for (int i = 1; i <= cnt; i++) kpow[i] = powmod((u32)pri[i], K);

    i64 vcount = 2 * sq + 10;
    w = (i64*)malloc(sizeof(i64) * (size_t)vcount);
    g = (u32*)calloc((size_t)vcount, sizeof(u32));
    id1 = (int*)calloc((size_t)sq + 4, sizeof(int));
    id2 = (int*)calloc((size_t)sq + 4, sizeof(int));
    m = 0;
    for (i64 l = 1, r; l <= N; l = r + 1) { i64 v = N / l; r = N / v; w[++m] = v; }
    for (int i = 1; i <= m; i++) { if (w[i] <= sq) id1[w[i]] = i; else id2[N / w[i]] = i; g[i] = (u32)(w[i] - 1); }
    for (int i = 1; i <= cnt; i++) {
        i64 p = pri[i];
        if (p * p > N) break;
        for (int j = 1; j <= m; j++) {
            if (w[j] < p * p) break;
            g[j] = g[j] - (g[idof(w[j] / p)] - (u32)(i - 1));
        }
    }
    visF = (u32*)calloc((size_t)vcount, sizeof(u32));
    Fval = (u32*)calloc((size_t)vcount, sizeof(u32));
    visS = (u32*)calloc((size_t)vcount, sizeof(u32));
    Sval = (u32*)calloc((size_t)vcount, sizeof(u32));

    u32 ans = 0;
    for (i64 l = 1, r; l <= N; l = r + 1) {
        i64 v = N / l; r = N / v;
        u32 q2 = (u32)((u64)v * (u64)v);
        ans += q2 * (SS(r) - SS(l - 1));
    }
    printf("%u\n", ans);
    return 0;
}
