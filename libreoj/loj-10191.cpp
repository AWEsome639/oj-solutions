// =====================================================================
// LOJ #10191  "Print Article"  (Yi Ben Tong 5.6 exercise 4; original HDU 3507)
// displayId = API id = 10191   (getProblem: meta.id == meta.displayId)
// TL 1000 ms / ML 512 MiB / checker = lines(caseSensitive) / fileIo = null
// ---------------------------------------------------------------------
// MODEL
//   n words with non-negative weights C[i].  Split 1..n into consecutive
//   blocks.  A block with weight sum s costs s*s + M.  Minimise the total.
//
// RECURRENCE
//   S[i] = C[1]+...+C[i]  (S[0] = 0)
//   dp[0] = 0,   dp[i] = min_{0 <= j < i} ( dp[j] + (S[i]-S[j])^2 + M )
//   answer = dp[n].                                  Complexity O(n) / case.
//
// PROOF THAT THE RECURRENCE IS EXACT (both directions)
//   (>=) Any legal partition of 1..n has a last block j+1..i whose cost is
//        exactly (S[i]-S[j])^2 + M, and the blocks before it form a legal
//        partition of 1..j, whose cost is at least dp[j].  Hence every
//        partition costs at least dp[i] as defined above.
//   (<=) Conversely, take the optimal partition of 1..j (cost dp[j]) and
//        append the single block j+1..i: that is a legal partition of 1..i
//        with cost dp[j] + (S[i]-S[j])^2 + M, so dp[i] is attainable.
//   Equality follows; by induction over i the value dp[n] is the optimum.
//
// CONVEX HULL TRICK
//   dp[i] - S[i]^2 - M = min_j ( dp[j] + S[j]^2  -  2*S[j]*S[i] )
//   Read index j as the line  y = m_j*x + b_j  with
//        m_j = -2*S[j],   b_j = dp[j] + S[j]^2,   queried at x = S[i].
//   Because C[i] >= 0 the prefix sums are non-decreasing, so
//      * the slopes m_j are inserted in non-increasing order, and
//      * the query points x = S[i] are non-decreasing,
//   which is exactly the monotone-CHT situation: a deque keeps the relevant
//   lines in insertion order; the query pointer only moves forward and each
//   line is pushed/popped at most once  =>  O(n) per test case.
//
//   Line L2 = (m2,b2) sitting between L1 = (m1,b1) and L3 = (m3,b3),
//   m1 > m2 > m3, is never a unique optimum when the crossing point of
//   (L1,L2) is not strictly left of the crossing point of (L2,L3):
//        (b2-b1)/(m1-m2) >= (b3-b2)/(m2-m3)
//   <=>  (b2-b1)*(m2-m3) >= (b3-b2)*(m1-m2)     [denominators are > 0]
//   Both products reach ~ 2*(sum C)^3, which overflows 64 bits for very
//   moderate data (n = 5e5, C_i = 1000  ->  2.5e17 * 5e8 = 1.25e26), so the
//   comparison is done in __int128.  No floating point is used anywhere,
//   hence no precision loss (no float-tolerance issue at all).
//
//   Equal slopes (a run of zero weights makes S[j] repeat): only the line
//   with the smaller intercept can ever be optimal; the other one is
//   dominated on the whole x range.  Dropping it is value preserving.
//
// RANGE / OVERFLOW
//   Everything numeric (dp, intercepts, crossing products) is __int128 and
//   printed digit by digit.  This is exact while (sum C_i) <= 4e12, which
//   covers the statement's range with a huge margin.
//
// INPUT / OUTPUT
//   Several test cases until EOF: "N M" then N integers (the reader is
//   token based, so any line breaking is fine).  N = 0 is legal: there is
//   exactly one partition of the empty sequence, its cost is 0.
//   judgeInfo.fileIo == null  =>  plain standard IO, no freopen needed.
//   checker = lines / caseSensitive  =>  exactly one integer per test case
//   (no special judge involved).  Output ends with a newline.
// =====================================================================
#include <cstdio>
#include <cstring>
#include <cmath>

static const int MAXN = 500000 + 8;

static long long S[MAXN];        // prefix sums
static __int128  dpv[MAXN];      // dp values
static long long qm[MAXN];       // hull: slope queue
static __int128  qb[MAXN];       // hull: intercept queue
static int qh, qt;               // hull occupies [qh, qt)

// ---------------------------- fast input -----------------------------
static const int BUFSZ = 1 << 20;
static char ibuf[BUFSZ];
static int  ilen = 0, ipos = 0;

static inline int gc(void) {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUFSZ, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static bool readInt(long long &out) {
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

// --------------------------- fast output -----------------------------
static void printInt128(__int128 v) {
    if (v < 0) { putchar('-'); v = -v; }
    char tmp[48];
    int p = 0;
    if (v == 0) {
        putchar('0');
        putchar('\n');
        return;
    }
    while (v > 0) {
        tmp[p++] = (char)('0' + (int)(v % 10));
        v /= 10;
    }
    while (p > 0) putchar(tmp[--p]);
    putchar('\n');
}

// ------------------------------ hull ---------------------------------
// Insert the line belonging to index j:  m = -2*S[j],  b = dp[j] + S[j]^2
static void hullPush(int j) {
    long long  m3 = -2LL * S[j];
    __int128   b3 = dpv[j] + (__int128)S[j] * (__int128)S[j];

    // equal slopes: keep the smaller intercept only
    while (qt - qh >= 1 && qm[qt - 1] == m3) {
        if (qb[qt - 1] <= b3) return;   // existing line is at least as good
        --qt;                           // new line strictly better everywhere
    }

    // remove a middle line that can never be the unique optimum
    while (qt - qh >= 2) {
        long long m1 = qm[qt - 2], m2 = qm[qt - 1];
        __int128  b1 = qb[qt - 2], b2 = qb[qt - 1];
        // m1 > m2 > m3 are guaranteed strictly decreasing here
        __int128 lhs = (b2 - b1) * (__int128)(m2 - m3);
        __int128 rhs = (b3 - b2) * (__int128)(m1 - m2);
        if (lhs >= rhs) --qt;           // L2 useless
        else break;
    }

    qm[qt] = m3;
    qb[qt] = b3;
    ++qt;
}

// value of the front line at x, then move the pointer while the next line
// is at least as good (x is non-decreasing, so this is amortised O(1))
static __int128 hullQuery(long long x) {
    while (qt - qh >= 2) {
        __int128 v0 = (__int128)qm[qh] * (__int128)x + qb[qh];
        __int128 v1 = (__int128)qm[qh + 1] * (__int128)x + qb[qh + 1];
        if (v1 <= v0) ++qh;
        else break;
    }
    return (__int128)qm[qh] * (__int128)x + qb[qh];
}

int main(void) {
    long long n, m;
    while (readInt(n)) {
        if (!readInt(m)) break;
        S[0] = 0;
        for (long long i = 1; i <= n; ++i) {
            long long c = 0;
            readInt(c);
            S[i] = S[i - 1] + c;        // C_i >= 0, no clamping, no magic
        }

        if (n <= 0) {                   // empty sequence: one empty partition
            printInt128(0);
            continue;
        }

        dpv[0] = 0;
        qh = qt = 0;
        hullPush(0);                    // line of j = 0

        for (long long i = 1; i <= n; ++i) {
            __int128 best = hullQuery(S[i]);
            dpv[i] = best + (__int128)S[i] * (__int128)S[i] + (__int128)m;
            hullPush((int)i);
        }
        printInt128(dpv[n]);
    }
    return 0;
}
