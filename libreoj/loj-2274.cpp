// LibreOJ #2274  "JXOI2017" Jia Fa  (displayId 2274, API id 2274)
//
// Problem: given n positive integers A[1..n], m pairwise distinct intervals
// [l_j, r_j] and positive integers a, k (1 <= k <= m), choose exactly k
// intervals; every chosen interval adds a to each A[i] it covers.  Maximize
// min_i A[i].  Sum of n and sum of m over all test cases are <= 2e5.
//
// Algorithm: binary search the answer x + left-to-right greedy feasibility.
//
// check(x): is there a choice of at most k intervals that makes every
// position >= x ?
//
// Greedy: sweep i = 1..n.  Maintain (1) cov(i), the number of already chosen
// intervals covering i, and (2) the not-yet-chosen intervals with left end
// <= i, keyed by their right end.  At position i, if A[i] + a*cov(i) < x we
// are forced to take d = ceil((x - A[i] - a*cov(i)) / a) more intervals that
// cover i; among all such available intervals, take the d ones with the
// largest right end.
//
// Correctness proof of the greedy (exchange argument):
// Assume a feasible solution S agrees with the greedy choices made so far.
// At position i, greedy's already chosen set P covers i exactly cov(i) times,
// so S must contain at least d intervals outside P that cover i (otherwise
// position i stays below x).  Let J_1..J_d be those intervals of S sorted by
// right end, and let I_1..I_d be the d largest available right ends sorted
// the same way; greedy picks I_t with r(I_t) >= r(J_t).  Swap J_t -> I_t in
// S.  Every I_t covers i because l(I_t) <= i <= r(I_t).  For any position
// p < i the coverage is unchanged (only P covered it, S still contains P).
// For any position p >= i the number of covering intervals does not decrease:
// #{t : r(I_t) >= p} >= #{t : r(J_t) >= p}.  Hence S' is feasible, has the
// same size, and agrees with greedy at i.  By induction on i the greedy
// prefix can always be extended to a feasible solution, and it uses the
// minimum possible number of intervals at every forced position, so it
// succeeds iff some choice of at most k intervals is feasible.
//
// "at most k" vs "exactly k": if t <= k intervals work, add any k - t further
// unused intervals (m >= k); additions only increase values, so exactly-k is
// feasible iff at-most-k is.  The greedy caps its count by k.
//
// Data structure: right ends are in [1, n], so instead of a heap keep
// cntEnd[r] = number of available intervals with right end r plus a pointer
// maxR (= largest non-empty relevant bucket).  Insertions raise maxR only
// when a strictly larger r arrives (each of the m intervals at most once);
// left moves of maxR only follow emptied buckets, so total work per check is
// O(n + m).  memset of the two arrays is O(n + m).
//
// Monotonicity: check(x) is monotone decreasing in x, so the answer is found
// by binary search on [min A, min A + a*k]: a position is covered by at most
// k chosen intervals, hence min_i(final) <= min A + a*k.
//
// Overflow: A_i <= 1e8, a <= 100 and k <= m <= 2e5 per the official limits,
// but even with a <= 1e9 the upper bound min A + a*k <= 1e8 + 2e14 fits in
// long long (9.22e18), so no clamping and no __int128 is needed.
//
// Complexity: O((n + m) * log(a*k + 1)) per test case, O(n + m) memory.

#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

static const int MAXN = 200005;

int n, m;
long long k, a;
long long A[MAXN];

struct Seg {
    int l, r;
} seg[MAXN];

int cntEnd[MAXN];           // cntEnd[r]: available intervals with right end r
long long delta[MAXN + 2];  // coverage difference array over positions

static bool cmpSeg(const Seg &u, const Seg &v) {
    return u.l < v.l;
}

// Does some choice of at most k intervals lift every position to >= x ?
bool check(long long x) {
    memset(cntEnd, 0, sizeof(int) * (n + 1));
    memset(delta, 0, sizeof(long long) * (n + 2));
    int ptr = 0;          // intervals seg[0..ptr) have left end <= current i
    int maxR = 0;         // largest relevant bucket index (upper bound)
    long long used = 0;   // number of chosen intervals
    long long cov = 0;    // number of chosen intervals covering position i
    for (int i = 1; i <= n; ++i) {
        cov += delta[i];
        while (ptr < m && seg[ptr].l <= i) {
            int r = seg[ptr].r;
            ++cntEnd[r];
            if (r > maxR) maxR = r;
            ++ptr;
        }
        while (maxR >= i && cntEnd[maxR] == 0) --maxR;
        long long cur = A[i] + a * cov;
        if (cur >= x) continue;
        long long need = (x - cur + a - 1) / a;   // forced additions at i
        if (used + need > k) return false;
        while (need > 0) {
            while (maxR >= i && cntEnd[maxR] == 0) --maxR;
            if (maxR < i) return false;           // no interval covers i left
            int take = cntEnd[maxR];
            if ((long long)take > need) take = (int)need;
            cntEnd[maxR] -= take;
            need -= take;
            used += take;
            cov += take;                          // covers [i, maxR]
            delta[maxR + 1] -= take;              // expires after maxR
        }
    }
    return true;
}

// ---- fast input ----
static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, 1 << 20, stdin);
        ipos = 0;
        if (ilen == 0) return EOF;
    }
    return ibuf[ipos++];
}

static long long readLL() {
    int c = gc();
    while (c != EOF && (c < '0' || c > '9')) c = gc();
    long long v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = gc();
    }
    return v;
}

int main() {
    int T = (int)readLL();
    while (T-- > 0) {
        n = (int)readLL();
        m = (int)readLL();
        k = readLL();
        a = readLL();
        long long minA = 0;
        for (int i = 1; i <= n; ++i) {
            A[i] = readLL();
            if (i == 1 || A[i] < minA) minA = A[i];
        }
        for (int j = 0; j < m; ++j) {
            seg[j].l = (int)readLL();
            seg[j].r = (int)readLL();
        }
        sort(seg, seg + m, cmpSeg);
        long long lo = minA;                 // feasible: no additions needed
        long long hi = minA + a * k;         // upper bound on the answer
        while (lo < hi) {
            long long mid = lo + (hi - lo + 1) / 2;
            if (check(mid)) lo = mid;
            else hi = mid - 1;
        }
        printf("%lld\n", lo);
    }
    return 0;
}
