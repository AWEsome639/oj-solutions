#include <bits/stdc++.h>
using namespace std;

/*
 * bzoj-P3529 [Sdoi2014] shu biao (number table)
 *
 * table entry (i,j) = sigma(gcd(i,j))   (sigma = sum of divisors)
 * Query (n,m,a): sum of all entries <= a over i<=n, j<=m, answer mod 2^31.
 *
 * Ans = sum_T floor(n/T) floor(m/T) * h(T),
 *       h(T) = sum_{d|T} sigma(d) [sigma(d) <= a] * mu(T/d)
 *
 * - sigma, mu sieved up to 1e5
 * - d sorted by sigma(d); queries sorted by a; sweep adds sigma(d)*mu(T/d)
 *   into every multiple T (Fenwick tree)
 * - each query walks the blocks where floor(n/l) and floor(m/l) are equal,
 *   using one Fenwick prefix per block (previous prefix carried over)
 * All arithmetic is done mod 2^31 (a power of two, so unsigned wraparound
 * mod 2^32 followed by masking is exact).
 */

typedef unsigned int u32;
typedef unsigned long long u64;

static const int MAXV = 100000;
static const u32 MOD2 = 2147483648u;   /* 2^31 */
static const u32 MASK = 2147483647u;   /* 2^31 - 1 */

static int mu[MAXV + 2];
static int sg[MAXV + 2];
static int ord2[MAXV + 2];
static u32 bit[MAXV + 2];
static int limN = 0;

struct Query {
    int n, m, id;
    long long a;
};
static Query qs[20005];
static u32 resBuf[20005];

static bool cmpA(const Query &x, const Query &y) { return x.a < y.a; }
static bool cmpSg(int x, int y) { return sg[x] < sg[y]; }

static inline void bitAdd(int i, u32 v) {
    for (; i <= limN; i += i & -i) bit[i] += v;
}
static inline u32 bitSum(int i) {
    u32 s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

static char ibuf[1 << 16];
static int iLen = 0, iPos = 0;
static inline int gc() {
    if (iPos == iLen) {
        iLen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        iPos = 0;
        if (iLen <= 0) return -1;
    }
    return (unsigned char)ibuf[iPos++];
}
static inline bool readInt(long long &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = neg ? -v : v;
    return true;
}

int main() {
    /* mu via the classic divisor-subtraction sieve */
    mu[1] = 1;
    for (int i = 1; i <= MAXV; i++)
        for (int j = i + i; j <= MAXV; j += i) mu[j] -= mu[i];
    /* sigma */
    for (int d = 1; d <= MAXV; d++)
        for (int t = d; t <= MAXV; t += d) sg[t] += d;
    for (int d = 1; d <= MAXV; d++) ord2[d] = d;
    sort(ord2 + 1, ord2 + MAXV + 1, cmpSg);

    long long Q = 0;
    if (!readInt(Q)) return 0;
    if (Q > 20000) Q = 20000;
    for (int i = 0; i < (int)Q; i++) {
        long long n, m, a;
        if (!readInt(n)) { Q = i; break; }
        readInt(m);
        readInt(a);
        if (n > MAXV) n = MAXV;
        if (m > MAXV) m = MAXV;
        if (n < 1) n = 1;
        if (m < 1) m = 1;
        qs[i].n = (int)n;
        qs[i].m = (int)m;
        qs[i].a = a;
        qs[i].id = i;
        int mn = (int)(n < m ? n : m);
        if (mn > limN) limN = mn;
    }
    int qn = (int)Q;
    sort(qs, qs + qn, cmpA);

    int ptr = 1;   /* next d (in sigma order) to be activated */
    for (int qi = 0; qi < qn; qi++) {
        long long a = qs[qi].a;
        while (ptr <= MAXV && (long long)sg[ord2[ptr]] <= a) {
            int d = ord2[ptr];
            int sd = sg[d];
            u32 pos = (u32)sd;
            u32 neg = (u32)(0u - (u32)sd);
            for (int t = d; t <= limN; t += d) {
                int mm = mu[t / d];
                if (mm == 1) bitAdd(t, pos);
                else if (mm == -1) bitAdd(t, neg);
            }
            ptr++;
        }
        int n = qs[qi].n, m = qs[qi].m;
        int mn = n < m ? n : m;
        u32 res = 0, prev = 0;
        int l = 1;
        while (l <= mn) {
            int q1 = n / l, q2 = m / l;
            int r = n / q1;
            int r2 = m / q2;
            if (r2 < r) r = r2;
            u32 cur = bitSum(r);
            u32 seg = (cur - prev) & MASK;
            prev = cur;
            u64 term = (u64)(u32)q1 * (u64)(u32)q2 % (u64)MOD2;
            term = term * (u64)seg % (u64)MOD2;
            res = (res + (u32)term) & MASK;
            l = r + 1;
        }
        resBuf[qs[qi].id] = res;
    }
    for (int i = 0; i < qn; i++) printf("%u\n", resBuf[i]);
    return 0;
}
