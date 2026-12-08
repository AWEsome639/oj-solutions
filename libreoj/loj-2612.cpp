// LOJ-2612  [NOIP2013] Hua Jiang (flower grower)   (displayId 2612, API id 2612)
// AC 259 / 881 = 29.40%   time 1000 ms   memory 128 MiB   checker: lines
//
// TASK
//   Given h[1..n]. Delete some elements; the kept sequence g[1..m] must satisfy
//   either  g1 < g2 > g3 < g4 > ...   or   g1 > g2 < g3 > g4 < ...
//   (i.e. for every i: g[2i] > g[2i-1] and g[2i] > g[2i+1], or the mirror image).
//   Maximize m.
//
// REDUCTION
//   The two conditions say exactly: every adjacent gap of g is non-zero and the
//   signs of the gaps alternate.  (Peaks/valleys at even positions <-> gap signs
//   +,-,+,-,... or -,+,-,+,... .)  So the answer is the length of the longest
//   strictly alternating subsequence (LAS) of h.
//
// STREAMING GREEDY  O(n) time, O(1) extra memory
//   Keep the last "accepted" height `prev`, the sign `dir` of the last accepted
//   gap, and the answer `cnt` (number of accepted elements, starts at 1).
//   For each new height x:
//     * x == prev      -> dropout: it can never help.  Two equal values can not
//                         be adjacent in g, and keeping either of them gives the
//                         same set of possible future gaps, so just skip it.
//     * x != prev      -> s = sign(x - prev).
//                         if dir == 0 or s != dir  (a new monotone run starts):
//                             accept x, cnt++, dir = s;
//                         else (same direction, still inside the same run):
//                             replace prev by x without counting -- the later,
//                             more extreme value of a run dominates (proof below).
//
// CORRECTNESS PROOF  (answer = R + 1, R = number of maximal runs of gap signs)
//   Step 1 (compression is free).  Let b[1..m'] be h with maximal blocks of
//   equal neighbours collapsed to one element.  Any alternating subsequence of
//   h maps to one of b of the same length (equal neighbours are interchangeable),
//   and vice versa.  Hence assume w.l.o.g. h == b, i.e. no two consecutive
//   values are equal.  If m' == 1 then the answer is 1 (take a single flower),
//   which the code prints because no accepted gap ever appears.
//   For m' >= 2 define d_i = sign(b[i+1] - b[i]) in {+1,-1}, i = 1..m'-1, and
//   let R be the number of maximal constant runs of (d_1..d_{m'-1}).
//
//   Upper bound  answer <= R + 1.
//     Take any alternating subsequence with indices i_1 < ... < i_L (L >= 2).
//     Its gap signs sign(b[i_{k+1}] - b[i_k]) alternate by definition.
//     If b[i_{k+1}] > b[i_k] then the net change over [i_k, i_{k+1}] is positive,
//     so at least one step inside that interval is positive: pick some j_k in
//     [i_k, i_{k+1}-1] with d_{j_k} = +1; symmetrically for a negative gap.
//     The intervals [i_k, i_{k+1}-1] are pairwise disjoint and ordered, so
//     j_1 < j_2 < ... < j_{L-1} and d_{j_1}, ..., d_{j_{L-1}} alternate.
//     A sequence of L-1 alternating signs occupies at least L-1 constant runs,
//     so R >= L-1, i.e. L <= R+1.
//
//   Lower bound  answer >= R + 1.
//     Let runs 1..R of d be [l_1..r_1], ..., [l_R..r_R]  (l_1 = 1, r_R = m'-1,
//     l_{k+1} = r_k + 1).  Choose the indices  p_0 = 1,  p_k = r_k + 1
//     (k = 1..R-1),  p_R = m'.  That is R+1 indices.  For k = 1..R the interval
//     of steps between p_{k-1} and p_k is [l_k .. r_k], whose steps all share
//     the sign of run k, and p_{k-1} < p_k.  Hence every chosen gap is non-zero
//     and its sign is the sign of run k; signs of consecutive runs differ by
//     maximality, so the chosen R+1 values are strictly alternating.
//
//   Both bounds are tight: answer = R + 1 for m' >= 2.
//
//   The code's `cnt` equals 1 + (number of accepted gaps).  The first non-zero
//   sign is accepted because `dir == 0`; afterwards exactly one element is
//   accepted per direction change and the last (most extreme) element of every
//   run is the one left in `prev`.  So accepted gaps = 1 + (R-1) = R and
//   cnt = R + 1, matching the formula.
//
// SUBTASKS
//   15% n<=10, 25% n<=25, 55% n<=1000/h<=1000, 80% n<=1e5 random,
//   100% n<=2e6, 0<=h<=1e9: this single O(n) streaming pass covers all of them;
//   it stores no height array at all (only a 1 MiB read buffer).
//
// ASCII ONLY, no <cmath> / no floating point, no 32-bit shift anywhere.

#include <cstdio>

static const int BUFSZ = 1 << 20;
static char ibuf[BUFSZ];
static int ipos = 0, ilen = 0;

static inline int gc(void) {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUFSZ, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

// Reads one integer (optional leading '-'). Returns false on end of input.
// The official data has 0 <= h_i <= 1e9, so the sign branch never fires there;
// it exists so that out-of-range negative heights are parsed exactly instead of
// being silently mis-read as positive (no silent fallback, see rule "no clamp").
static bool readInt(long long &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') {
        neg = true;
        c = gc();
    }
    if (c < '0' || c > '9') return false;   // a lone '-' is malformed input
    long long v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = gc();
    }
    out = neg ? -v : v;
    return true;
}

int main(void) {
    long long n;
    if (!readInt(n)) return 0;       // empty input: nothing to output
    if (n < 0) {                     // impossible under n >= 1: fail loudly
        fputs("bad n: negative\n", stderr);
        return 1;
    }
    if (n == 0) {                    // only reachable out of the official range
        fputs("0\n", stdout);
        return 0;
    }
    long long prev;
    if (!readInt(prev)) {            // truncated input: fail loudly, never silently
        fputs("input truncated: missing h[1]\n", stderr);
        return 1;
    }

    long long cnt = 1;               // one flower is always keepable
    long long dir = 0;               // 0 = no accepted gap yet
    for (long long i = 1; i < n; ++i) {
        long long x;
        if (!readInt(x)) {           // truncated input: fail loudly
            fputs("input truncated: fewer than n heights\n", stderr);
            return 1;
        }
        if (x == prev) continue;     // drop duplicates: cannot be adjacent in g
        long long s = (x > prev) ? 1 : -1;
        if (dir == 0 || s != dir) {  // a new monotone run begins here
            ++cnt;
            dir = s;
        }
        prev = x;                    // keep the most extreme value of the run
    }
    printf("%lld\n", cnt);
    return 0;
}
