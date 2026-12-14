#include <bits/stdc++.h>
using namespace std;

// LOJ 4068 : count permutations p of [n] with p_i > m for i <= m and p_i != i.
//
// Positions 1..m must be filled from the k = n-m values m+1..n  (P(k,m) ways).
// The remaining k positions then get the remaining k values; a fixed point is
// possible only at one of the s = n-2m values > m that stayed unused, so with
//      g(k,s) = # permutations of [k] in which a fixed set of s elements is
//               never fixed = sum_{i<=s} (-1)^i C(s,i) (k-i)!
// the answer is  P(k,m) * g(k,s) = k!/s! * g(k,s).
//
// g obeys g(k,s) = g(k-1,s) + g(k,s+1) on 0 <= s <= k.  Carrying
//        A = g(k,s),   B = g(k+1,s) - g(k,s)
// gives four exact O(1) moves on the (k,s) grid (each one is invertible):
//        k+1 :  A' = A+B ,               B' = (s+1)A' + (k+1-s)B
//        k-1 :  B' = (B-(s+1)A)/(k-s) ,  A' = A-B'
//        s+1 :  A' = (B-(s+1)A)/(k-s) ,  B' = B-A'
//        s-1 :  B' = B+A ,               A' = (B'-(k-s+1)A)/s
//
// Queries are visited along a Hilbert curve of the (k,s) plane, which keeps the
// walk short for *any* query distribution.  Each move is a long dependency
// chain, so the walk is split into two halves whose runs (maximal blocks of one
// move kind) are executed pairwise inside one loop: the two chains are
// independent, so the CPU overlaps them.

static const unsigned int MOD = 998244353u;
static const int MAXN = 200005;

static unsigned int fact_[MAXN + 2], invfact_[MAXN + 2], invs_[MAXN + 4];
static unsigned int res_[MAXN];
static int SK[MAXN], SS[MAXN], SI[MAXN];
static long long HKey[MAXN];
static int NQ;

// --------------------------------------------------------------------- io
static char ibuf[1 << 23];
static int ipos = 0, ilen = 0;
static inline int gc(void) {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static inline int readInt(void) {
    int c = gc();
    while (c < '0' || c > '9') { if (c < 0) return -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
static char obuf[1 << 22];
static int opos = 0;
static inline void writeUInt(unsigned int v) {
    char tmp[12]; int n = 0;
    if (!v) tmp[n++] = '0';
    while (v) { tmp[n++] = (char)('0' + v % 10); v /= 10; }
    while (n) obuf[opos++] = tmp[--n];
    obuf[opos++] = '\n';
}

// ----------------------------------------------------------------- walker
struct Wk { unsigned int A, B; int k, s; };

static inline void sUpW(Wk &x) {          // s -> s+1   (needs s < k)
    unsigned long long t = x.B + MOD - (unsigned long long)(x.s + 1) * x.A % MOD;
    if (t >= MOD) t -= MOD;
    unsigned int a2 = (unsigned int)(t * invs_[x.k - x.s] % MOD);
    x.B = x.B >= a2 ? x.B - a2 : x.B + MOD - a2;
    x.A = a2;
    ++x.s;
}
static inline void sDownW(Wk &x) {        // s -> s-1   (needs s > 0)
    unsigned int b2 = x.B + x.A; if (b2 >= MOD) b2 -= MOD;
    unsigned long long t = b2 + MOD - (unsigned long long)(x.k - x.s + 1) * x.A % MOD;
    if (t >= MOD) t -= MOD;
    x.A = (unsigned int)(t * invs_[x.s] % MOD);
    x.B = b2;
    --x.s;
}
static inline void kUpW(Wk &x) {          // k -> k+1
    unsigned int a2 = x.A + x.B; if (a2 >= MOD) a2 -= MOD;
    unsigned long long t = (unsigned long long)(x.s + 1) * a2
                         + (unsigned long long)(x.k + 1 - x.s) * x.B;
    x.B = (unsigned int)(t % MOD);
    x.A = a2;
    ++x.k;
}
static inline void kDownW(Wk &x) {        // k -> k-1   (needs s < k)
    unsigned long long t = x.B + MOD - (unsigned long long)(x.s + 1) * x.A % MOD;
    if (t >= MOD) t -= MOD;
    unsigned int b = (unsigned int)(t * invs_[x.k - x.s] % MOD);
    x.A = x.A >= b ? x.A - b : x.A + MOD - b;
    x.B = b;
    --x.k;
}

template<void (*MA)(Wk &), void (*MB)(Wk &)>
static inline void runN(Wk &P, Wk &Q, int c) {
    for (int j = 0; j < c; j++) { MA(P); MB(Q); }
}
template<void (*MA)(Wk &)>
static inline void run1(Wk &P, int c) {
    for (int j = 0; j < c; j++) MA(P);
}

// one run of P (phase pa) next to one run of Q (phase pb); phases:
// 0 = s--, 1 = k++, 2 = k--, 3 = s++
static inline void runPair(Wk &P, int pa, Wk &Q, int pb, int c) {
    switch (pa * 4 + pb) {
        case  0: runN<sDownW, sDownW>(P, Q, c); break;
        case  1: runN<sDownW, kUpW>  (P, Q, c); break;
        case  2: runN<sDownW, kDownW>(P, Q, c); break;
        case  3: runN<sDownW, sUpW>  (P, Q, c); break;
        case  4: runN<kUpW,   sDownW>(P, Q, c); break;
        case  5: runN<kUpW,   kUpW>  (P, Q, c); break;
        case  6: runN<kUpW,   kDownW>(P, Q, c); break;
        case  7: runN<kUpW,   sUpW>  (P, Q, c); break;
        case  8: runN<kDownW, sDownW>(P, Q, c); break;
        case  9: runN<kDownW, kUpW>  (P, Q, c); break;
        case 10: runN<kDownW, kDownW>(P, Q, c); break;
        case 11: runN<kDownW, sUpW>  (P, Q, c); break;
        case 12: runN<sUpW,   sDownW>(P, Q, c); break;
        case 13: runN<sUpW,   kUpW>  (P, Q, c); break;
        case 14: runN<sUpW,   kDownW>(P, Q, c); break;
        default: runN<sUpW,   sUpW>  (P, Q, c); break;
    }
}
static inline void runOne(Wk &P, int ph, int c) {
    switch (ph) {
        case 0: run1<sDownW>(P, c); break;
        case 1: run1<kUpW>(P, c); break;
        case 2: run1<kDownW>(P, c); break;
        default: run1<sUpW>(P, c); break;
    }
}

// location of a query in the Hilbert order of the (k,s) plane
static inline long long hilbertOrder(int x, int y, int pw, int rot) {
    if (pw == 0) return 0;
    int h = 1 << (pw - 1);
    int seg = (x < h) ? ((y < h) ? 0 : 3) : ((y < h) ? 1 : 2);
    seg = (seg + rot) & 3;
    const int rotDelta[4] = {3, 0, 0, 1};
    int nx = x & (x ^ h), ny = y & (y ^ h);
    int nrot = (rot + rotDelta[seg]) & 3;
    long long sub = 1LL << (2 * pw - 2);
    long long add = hilbertOrder(nx, ny, pw - 1, nrot);
    return seg * sub + ((seg == 1 || seg == 2) ? add : (sub - add - 1));
}
static bool hCmp(int x, int y) { return HKey[x] < HKey[y]; }

// ------------------------------------------------------------ one walker
struct Run {
    Wk x;
    int i;        // index inside its own slice
    int ph;       // current phase 0..3, 4 = choose next phase, -1 = finished
    int rem;      // moves left in the current run
    int tk, ts;   // target point of the current query
};
static int BASE, LIM;   // slice start and end for this walker

static inline int phaseCount(Run &r) {
    switch (r.ph) {
        case 0: return r.x.s - (r.x.s < r.ts ? r.x.s : r.ts);   // s-- down to min
        case 1: return r.tk - r.x.k;                            // k++
        case 2: return r.x.k - r.tk;                            // k--
        default: return r.ts - r.x.s;                           // s++
    }
}

// move to the next phase that actually has work (or finish the walk)
static void normalize(Run &r, int base, int cnt) {
    for (;;) {
        if (r.ph >= 4) {
            if (r.i >= cnt) { r.ph = -1; r.rem = 0; return; }
            int t = base + r.i;
            r.tk = SK[t]; r.ts = SS[t];
            r.ph = 0;
        }
        int c = phaseCount(r);
        if (c > 0) { r.rem = c; return; }
        r.ph++;
        if (r.ph >= 4) {                    // query finished: store the answer
            unsigned int a = r.x.A;
            a = (unsigned int)((unsigned long long)a * fact_[r.tk] % MOD);
            a = (unsigned int)((unsigned long long)a * invfact_[r.ts] % MOD);
            res_[SI[base + r.i]] = a;
            ++r.i;
            r.ph = 4;
        }
    }
}

int main() {
    int T = readInt();
    if (T <= 0) return 0;
    if (T > MAXN - 1) T = MAXN - 1;

    int maxN = 0;
    for (int i = 0; i < T; i++) {
        int n = readInt(), m = readInt();
        if (n < 0) { T = i; break; }
        if (n > maxN) maxN = n;
        if (m < 0) m = 0;
        int k = n - m, s = n - 2 * m;
        if (s < 0) { res_[i] = 0; continue; }
        SK[NQ] = k; SS[NQ] = s; SI[NQ] = i; ++NQ;
    }

    fact_[0] = 1;
    for (int i = 1; i <= maxN + 1; i++)
        fact_[i] = (unsigned int)((unsigned long long)fact_[i - 1] * i % MOD);
    invs_[1] = 1;
    for (int i = 2; i <= maxN + 2; i++)
        invs_[i] = (unsigned int)(MOD - (unsigned long long)(MOD / i) * invs_[MOD % i] % MOD);
    {
        unsigned int e = MOD - 2, base = fact_[maxN], r = 1;
        while (e) {
            if (e & 1) r = (unsigned int)((unsigned long long)r * base % MOD);
            base = (unsigned int)((unsigned long long)base * base % MOD);
            e >>= 1;
        }
        invfact_[maxN] = r;
        for (int i = maxN - 1; i >= 0; i--)
            invfact_[i] = (unsigned int)((unsigned long long)invfact_[i + 1] * (i + 1) % MOD);
    }

    if (NQ > 0) {
        for (int i = 0; i < NQ; i++) HKey[i] = hilbertOrder(SK[i], SS[i], 18, 0);
        static int idx[MAXN];
        for (int i = 0; i < NQ; i++) idx[i] = i;
        sort(idx, idx + NQ, hCmp);
        {
            static int t1[MAXN], t2[MAXN], t3[MAXN];
            for (int i = 0; i < NQ; i++) { t1[i] = SK[idx[i]]; t2[i] = SS[idx[i]]; t3[i] = SI[idx[i]]; }
            for (int i = 0; i < NQ; i++) { SK[i] = t1[i]; SS[i] = t2[i]; SI[i] = t3[i]; }
        }

        int half = NQ / 2;
        Run A, B;
        A.x.A = 1; A.x.B = 0; A.x.k = 0; A.x.s = 0; A.i = 0; A.ph = 4; A.rem = 0; A.tk = A.ts = 0;
        B = A;
        normalize(A, 0, half);
        normalize(B, half, NQ - half);
        for (;;) {
            if (A.ph >= 0 && B.ph >= 0) {
                int c = A.rem < B.rem ? A.rem : B.rem;
                runPair(A.x, A.ph, B.x, B.ph, c);
                A.rem -= c; B.rem -= c;
                if (!A.rem) { A.ph++; normalize(A, 0, half); }
                if (!B.rem) { B.ph++; normalize(B, half, NQ - half); }
            } else if (A.ph >= 0) {
                runOne(A.x, A.ph, A.rem);
                A.ph++; normalize(A, 0, half);
            } else if (B.ph >= 0) {
                runOne(B.x, B.ph, B.rem);
                B.ph++; normalize(B, half, NQ - half);
            } else break;
        }
    }

    for (int i = 0; i < T; i++) writeUInt(res_[i]);
    if (opos) fwrite(obuf, 1, opos, stdout);
    return 0;
}
// Memory O(n).  Time O(n*sqrt(T)) grid moves worst case, O(1) per move.
