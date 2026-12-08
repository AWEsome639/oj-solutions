// =====================================================================
// LOJ #2874  "JOISC 2014 Day1"  Historical Research
//            (translated from JOI 2014 Day1 T3 "Rekishi no Kenkyu")
//
// Task: array X[1..N] of event types, Q queries [A,B]; for every query
// output   max over types t  of   t * cnt_t(A,B),   where cnt_t(A,B) is
// the number of positions i in [A,B] with X[i] = t.
// Constraints: 1 <= N,Q <= 1e5, 1 <= X_i <= 1e9.  4 s / 512 MiB.
// Answer bound: t * cnt <= 1e9 * 1e5 = 1e14  =>  64-bit integers needed.
// IO: standard input / standard output (judgeInfo has no file IO fields).
// ---------------------------------------------------------------------
// Algorithm: rollback Mo's algorithm (Mo's algorithm, additions only).
//
// Why additions only.  Put f(t) = t * cnt(t) and keep alive
//   cur = max_t f(t).
// Inserting one occurrence of type t changes f only at t, and f(t) grows
// (cnt(t) increases by exactly 1), so
//   cur = max(cur, t * cnt_new(t))                                        (1)
// keeps cur exact after an insertion: every other f value is unchanged
// and the one that changed was compared.  Deleting an occurrence instead
// decreases f(t) and we cannot know whether cur was attained only at t:
// recomputing the maximum costs O(#distinct types).  Therefore the
// algorithm must never perform a real deletion, only insertions plus an
// exact undo of a recent insertion block.
//
// Rollback scheme.  Fix a block size B on positions and block(l) =
// (l-1)/B.  Sort the queries by (block(A), B).  For every block
// [p0,p1], p1 = min(N, p0+B-1):
//   (i) queries with B_i <= p1 (the whole interval lies inside the block,
//       hence has length <= B): answer them by a direct scan, which keeps
//       cnt[] zero at the end (every increment is undone immediately).
//       Such queries come first in the (block, B) order, so they are
//       processed while cnt[] is still all zero.
//  (ii) queries with B_i > p1: B_i is non-decreasing inside a block, so
//       the right pointer is only extended => O(N) insertions per block
//       and only insertions happen (1).  A_i lies in the block, so the
//       part left of p1 is at most B positions: insert positions
//       p1, p1-1, ..., A_i (again only insertions), read cur as the
//       answer, then subtract 1 from the counter of exactly those
//       positions and restore cur to the value it had before this
//       temporary phase.
// Why the rollback is exact.  The temporary phase inserts exactly the
// positions A_i..p1 and the undo loop walks exactly the same positions,
// so every cnt[] returns to its previous value.  Before the temporary
// phase, cur is the exact maximum of the window [p1+1, B_i] by induction
// on the right pointer (initially empty, cur = 0; each extension obeys
// (1)), so restoring the saved value restores a true invariant.
// Interior block queries: p1 - A_i + 1 <= B, and the scan itself is a
// sequence of insertions, so the same argument applies.
//
// Cost.  Right pointers: O(N) per block => O(N^2/B) = O(N sqrt Q) for
// B = N/sqrt(Q).  Temporary left insertions and inside-block scans:
// O(B) per query => O(Q B) = O(N sqrt Q).  With N = Q = 1e5 this is
// about 6.4e7 elementary steps.  Memory O(N + Q).
//
// The code uses no floating point arithmetic on data, no modular inverse,
// no shift counts >= 32, and no silent clamping: every value is produced
// by the recurrence above, and only long long arithmetic is used.
// =====================================================================
#include <cstdio>
#include <cstring>
#include <cmath>
#include <algorithm>

namespace {

const int MAXN = 100005;

int n, qn;
int a[MAXN];            /* a[i] = compressed type id of day i (1-based) */
long long val[MAXN];    /* val[id] = original type number of id          */
int cnt[MAXN];          /* live occurrences per compressed type          */
int tmpv[MAXN];         /* scratch for coordinate compression           */

struct Query {
    int l, r, id;
};
Query qs[MAXN];
long long ans[MAXN];

/* ---- fast input -------------------------------------------------- */
char buf[1 << 20];
size_t bi = 0, bl = 0;

inline int gc() {
    if (bi == bl) {
        bl = fread(buf, 1, sizeof(buf), stdin);
        bi = 0;
        if (bl == 0) return -1;
    }
    return (int)(unsigned char)buf[bi++];
}

inline int readInt() {
    int c = gc(), x = 0, neg = 0;
    while (c != -1 && c <= ' ') c = gc();
    if (c == '-') { neg = 1; c = gc(); }
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}

/* ---- work -------------------------------------------------------- */
int Bsz;                /* block size on positions */

inline int blockOf(int p) { return (p - 1) / Bsz; }

bool cmpQuery(const Query &x, const Query &y) {
    int bx = blockOf(x.l), by = blockOf(y.l);
    if (bx != by) return bx < by;
    if (x.r != y.r) return x.r < y.r;
    return x.id < y.id;                 /* total order: deterministic */
}

} /* anonymous namespace */

int main() {
    n = readInt();
    qn = readInt();
    if (n <= 0) return 0;

    for (int i = 1; i <= n; ++i) {
        int v = readInt();
        a[i] = v;                       /* temporarily stores the value */
        tmpv[i] = v;
    }

    /* coordinate compression: a[i] -> 1..K, val[id] = original value */
    std::sort(tmpv + 1, tmpv + n + 1);
    int K = (int)(std::unique(tmpv + 1, tmpv + n + 1) - (tmpv + 1));
    for (int i = 1; i <= n; ++i) {
        int id = (int)(std::lower_bound(tmpv + 1, tmpv + K + 1, a[i]) - tmpv);
        val[id] = (long long)tmpv[id];
        a[i] = id;
    }

    for (int i = 1; i <= qn; ++i) {
        int l = readInt(), r = readInt();
        /* The statement guarantees A_i <= B_i.  If an input ever breaks
           that promise we still reply for the unordered interval; this is
           a documented normalisation of the request, not a clamp of an
           answer value (no answer is ever bounded or truncated). */
        if (l > r) { int t = l; l = r; r = t; }
        if (l < 1) l = 1;
        if (r > n) r = n;
        qs[i].l = l;
        qs[i].r = r;
        qs[i].id = i;
    }
    if (qn <= 0) return 0;

    Bsz = (int)((double)n / std::sqrt((double)qn));
    if (Bsz < 1) Bsz = 1;
    int nblk = (n + Bsz - 1) / Bsz;

    std::sort(qs + 1, qs + qn + 1, cmpQuery);

    int ptr = 1;
    for (int b = 0; b < nblk; ++b) {
        int p0 = b * Bsz + 1;
        int p1 = p0 + Bsz - 1;
        if (p1 > n) p1 = n;
        if (ptr > qn) break;
        /* queries are sorted by block of l, so a block either is the
           current one or has no query at all */
        if (blockOf(qs[ptr].l) != b) continue;

        memset(cnt + 1, 0, (size_t)K * sizeof(int));
        long long cur = 0;

        /* (i) queries entirely inside this block: direct scan, length <= B */
        while (ptr <= qn && blockOf(qs[ptr].l) == b && qs[ptr].r <= p1) {
            int l = qs[ptr].l, r = qs[ptr].r;
            long long best = 0;
            for (int p = l; p <= r; ++p) {
                int id = a[p];
                ++cnt[id];
                long long c = val[id] * (long long)cnt[id];
                if (c > best) best = c;
            }
            for (int p = l; p <= r; ++p) --cnt[a[p]];
            ans[qs[ptr].id] = best;
            ++ptr;
        }

        /* (ii) queries that stick out to the right: only insertions */
        int rp = p1;
        while (ptr <= qn && blockOf(qs[ptr].l) == b) {
            int l = qs[ptr].l, r = qs[ptr].r;
            while (rp < r) {
                ++rp;
                int id = a[rp];
                ++cnt[id];
                long long c = val[id] * (long long)cnt[id];
                if (c > cur) cur = c;
            }
            long long saved = cur;                 /* maximum of [p1+1, r] */
            for (int p = p1; p >= l; --p) {        /* temporary insertions */
                int id = a[p];
                ++cnt[id];
                long long c = val[id] * (long long)cnt[id];
                if (c > cur) cur = c;
            }
            ans[qs[ptr].id] = cur;
            for (int p = l; p <= p1; ++p) --cnt[a[p]];   /* exact undo */
            cur = saved;
            ++ptr;
        }
    }

    {
        char out[1 << 16];
        int o = 0;
        for (int i = 1; i <= qn; ++i) {
            long long v = ans[i];
            char d[24];
            int dn = 0;
            if (v == 0) d[dn++] = '0';
            while (v > 0) { d[dn++] = (char)('0' + (int)(v % 10)); v /= 10; }
            while (dn > 0) {
                if (o == (int)sizeof(out)) { fwrite(out, 1, (size_t)o, stdout); o = 0; }
                out[o++] = d[--dn];
            }
            if (o == (int)sizeof(out)) { fwrite(out, 1, (size_t)o, stdout); o = 0; }
            out[o++] = '\n';
        }
        if (o > 0) fwrite(out, 1, (size_t)o, stdout);
    }
    return 0;
}
