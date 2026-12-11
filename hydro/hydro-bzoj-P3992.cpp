/*
 * BZOJ P3992  [SDOI2015] Sequence Statistics
 * Hydro id: bzoj-P3992
 *
 * ---------------------------------------------------------------
 * 1. Restatement
 * ---------------------------------------------------------------
 * Let S be a set of distinct integers in [0, M-1], M prime, 3 <= M <= 8000.
 * Count the number of length-N sequences (a_1,...,a_N) with every a_i in S
 * such that  (a_1 * a_2 * ... * a_N) mod M == x.
 * Answer modulo 1004535809.   1 <= N <= 1e9,  1 <= x <= M-1.
 *
 * ---------------------------------------------------------------
 * 2. Reduction : multiplicative group is cyclic
 * ---------------------------------------------------------------
 * Because M is prime, (Z/MZ)^* = {1,...,M-1} is a cyclic group of order
 * L = M-1.  Pick a primitive root g; every nonzero residue has a unique
 * discrete logarithm  e(r) in [0,L-1]  with  g^e == r (mod M).
 * Then for nonzero factors
 *
 *        prod a_i == x  (mod M)   <=>   sum e(a_i) == e(x)  (mod L).
 *
 * Hence the task becomes: in the ring  Z[z]/(z^L - 1)  over the field
 * F_p, p = 1004535809, compute
 *
 *        A(z) = sum_{a in S, a != 0} z^{e(a)}      (multiplicity counted)
 *
 * and output the coefficient of z^{e(x)} in A(z)^N.
 *
 * A factor 0 in S can never help: x >= 1, so any sequence containing a 0
 * has product 0 != x.  All zero elements are therefore simply dropped.
 * (A defensive branch for x == 0 is kept at the end; it never triggers on
 *  valid data because the statement guarantees x >= 1.)
 *
 * ---------------------------------------------------------------
 * 3. Cyclic powering with NTT
 * ---------------------------------------------------------------
 * Cyclic convolution of length L is a plain convolution of length 2L-1
 * followed by one fold (index i+L is added back into i).  Choose
 * K = 2^ceil(log2(2L-1)) <= 2^14, which divides p-1 = 479 * 2^21, so an
 * NTT of size K exists modulo p (primitive root 3).  Binary powering
 * costs O(log N) cyclic convolutions, i.e. O(K log K log N) time.
 *
 * ---------------------------------------------------------------
 * 4. Complexity
 * ---------------------------------------------------------------
 * O(M log M + K log K log N) with K <= 16384; memory O(K + M).
 * Worst case (M = 7993, N = 1e9): ~60 convolutions of size 16384.
 */

#include <cstdio>
#include <cstring>
#include <cstdlib>

typedef long long ll;

static const int MOD = 1004535809; /* 479 * 2^21 + 1, 3 is a primitive root */
static const int PR = 3;           /* primitive root of MOD                */
static const int MAXM = 8000;      /* M <= 8000 => L = M-1 <= 7999          */
static const int MAXK = 16384;     /* smallest power of two >= 2*7999       */

static int pw_mod(int a, long long e, int m) { /* a^e mod m */
    ll r = 1 % m, b = a % m;
    while (e > 0) {
        if (e & 1LL) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return (int)r;
}

static int nttK = 1; /* current transform length, a power of two */

/* in-place NTT of length n (n power of two, n | MOD-1); invert = 0/1 */
static void ntt(int *a, int n, int invert) {
    for (int i = 1, j = 0; i < n; i++) { /* bit reversal permutation */
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) { int t = a[i]; a[i] = a[j]; a[j] = t; }
    }
    for (int len = 2; len <= n; len <<= 1) {
        int w = pw_mod(PR, (MOD - 1) / len, MOD);      /* primitive len-th root */
        if (invert) w = pw_mod(w, MOD - 2, MOD);       /* inverse root          */
        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            ll wn = 1;
            for (int j = 0; j < half; j++) {
                int u = a[i + j];
                int v = (int)(wn * a[i + j + half] % MOD);
                int s = u + v; if (s >= MOD) s -= MOD;
                int d = u - v; if (d < 0) d += MOD;
                a[i + j] = s;
                a[i + j + half] = d;
                wn = wn * w % MOD;
            }
        }
    }
    if (invert) {
        int ninv = pw_mod(n, MOD - 2, MOD);
        for (int i = 0; i < n; i++) a[i] = (int)((ll)a[i] * ninv % MOD);
    }
}

static int bufA[MAXK], bufB[MAXK];

/* res = a * b  in Z[z]/(z^L - 1);  a, b, res are arrays of length L,
 * res may alias a or b because both inputs are copied into work buffers
 * before any write happens. */
static void cyc_mul(const int *a, const int *b, int *res, int L) {
    const int K = nttK;
    for (int i = 0; i < K; i++) {
        bufA[i] = (i < L) ? a[i] : 0;
        bufB[i] = (i < L) ? b[i] : 0;
    }
    ntt(bufA, K, 0);
    ntt(bufB, K, 0);
    for (int i = 0; i < K; i++) bufA[i] = (int)((ll)bufA[i] * bufB[i] % MOD);
    ntt(bufA, K, 1);
    /* K >= 2L-1, so a product index is at most 2L-2 < K: exactly one fold */
    for (int i = 0; i < L; i++) {
        ll v = bufA[i];
        if (i + L < K) v += bufA[i + L];
        res[i] = (int)(v % MOD);
    }
}

static int polyA[MAXM], polyB[MAXM], polyT[MAXM];

/* smallest prime factors of L = M-1 (trial division, L <= 7999) */
static int primesOf(int L, int *dst) {
    int cnt = 0, t = L;
    for (int d = 2; (ll)d * d <= t; d++) {
        if (t % d == 0) {
            dst[cnt++] = d;
            while (t % d == 0) t /= d;
        }
    }
    if (t > 1) dst[cnt++] = t;
    return cnt;
}

int main(void) {
    int N = 0, M = 0, x = 0, s = 0;

    /* Some old BZOJ data files carry a leading compression header line,
     * literally the word "Uncompress", in front of the real data.  Read the
     * first token as text: a numeric token is N itself, anything else is a
     * header to be discarded (then the four plain integers follow).
     * On clean data this costs one atoi() and changes nothing.             */
    char tok[40];
    if (scanf("%39s", tok) != 1) return 0;
    int numeric = (tok[0] >= '0' && tok[0] <= '9') || tok[0] == '+' || tok[0] == '-';
    if (numeric) {
        N = atoi(tok);
        if (scanf("%d %d %d", &M, &x, &s) != 3) return 0;
    } else {
        if (scanf("%d %d %d %d", &N, &M, &x, &s) != 4) return 0;
    }

    static int sv[MAXM];
    for (int i = 0; i < s; i++) scanf("%d", &sv[i]);

    const int L = M - 1;

    /* ---- x == 0 branch (not present in valid data, kept for safety) ----
     * product == 0 (mod M)  <=>  at least one chosen factor is 0.        */
    if (x == 0) {
        int zeros = 0;
        for (int i = 0; i < s; i++) if (sv[i] == 0) zeros++;
        int all = pw_mod(s % MOD, N, MOD);
        int nz = pw_mod((s - zeros) % MOD, N, MOD);
        int ans = all - nz; if (ans < 0) ans += MOD;
        printf("%d\n", ans);
        return 0;
    }

    /* ---- N == 0: empty product equals 1 (not present in valid data) ---- */
    if (N == 0) { printf("%d\n", (x == 1) ? 1 : 0); return 0; }

    /* ---- primitive root of M (M prime) ---- */
    int fac[16], nf = primesOf(L, fac);
    int g = 1;
    for (int cand = 2; cand < M; cand++) {
        int ok = 1;
        for (int i = 0; i < nf && ok; i++)
            if (pw_mod(cand, L / fac[i], M) == 1) ok = 0;
        if (ok) { g = cand; break; }
    }

    /* ---- discrete logarithm table: logv[g^e mod M] = e ---- */
    static int logv[MAXM];
    for (int i = 0; i < M; i++) logv[i] = -1;
    {
        ll cur = 1;
        for (int e = 0; e < L; e++) {
            logv[(int)cur] = e;
            cur = cur * g % M;
        }
    }

    /* ---- exponent-count vector of S (zeros are useless, see header) ---- */
    memset(polyA, 0, sizeof(int) * (size_t)L);
    int nz = 0;
    for (int i = 0; i < s; i++) {
        int a = sv[i];
        if (a == 0) continue;
        polyA[logv[a]]++;
        nz++;
    }

    if (nz == 0) { /* no usable factor at all, x >= 1 is unreachable */
        printf("0\n");
        return 0;
    }

    /* ---- transform length ---- */
    nttK = 1;
    while (nttK < 2 * L - 1) nttK <<= 1;

    /* ---- binary powering of polyA, result in polyB ---- */
    memset(polyB, 0, sizeof(int) * (size_t)L);
    polyB[0] = 1; /* multiplicative identity of the ring */
    int *base = polyA, *acc = polyB, *tmp = polyT;
    long long e = N;
    while (e > 0) {
        if (e & 1LL) {
            cyc_mul(acc, base, tmp, L);
            int *sw = acc; acc = tmp; tmp = sw; /* acc <- product */
        }
        e >>= 1;
        if (e > 0) {
            cyc_mul(base, base, tmp, L);
            int *sw = base; base = tmp; tmp = sw; /* base <- base^2 */
        }
    }

    printf("%d\n", acc[logv[x]] % MOD);
    return 0;
}
