// Luogu P14563 / Hydro luogu-P14563 : "Jump" (Yuki's zebra crossing)
//
// PROBLEM
//   A line of n cells, s[i] = '1' white, '0' black.  From x one jump may reach
//   any y with |x-y| <= k.  For a query (a,b), a != b, s[a] = s[b] = '1', output
//     (1) the minimum number of BLACK cells landed on,
//     (2) if t = 1, the minimum number of jumps among all paths achieving (1).
//
// ---------------------------------------------------------------------------
// DERIVATION
// ---------------------------------------------------------------------------
// Write the white cells as w[1] < w[2] < ... .  A pair of consecutive whites
// with distance d = w[i+1]-w[i] > k is called a GAP; it consists of black cells
// only.  Crossing a gap needs at least ceil(d/k) jumps, hence at least
// c = ceil(d/k)-1 black landings, and exactly c is attainable (jump k each
// time).  Every landing strictly between two consecutive whites is black, so
// the landings used to cross gap i are exactly the ones inside gap i; the gaps
// are disjoint, hence the counts add and no black landing can serve two gaps.
// Therefore
//
//   minBlack(a,b) = SUM of c over all gaps between a and b,
//
// which is additive, so define the absolute level
//
//   L[white w]       = SUM of c over the gaps left of w,
//   L[black x]       = L[p] + ceil((x-p)/k),  p = previous white,
//   L[first white]   = 0.
//
// Then minBlack(a,b) = L[b]-L[a].  Moreover, a path is min-cost iff EVERY
// landing y made from x satisfies
//        y-x <= k   and   L[y] = L[x] + (s[y]=='0' ? 1 : 0),         (legal jump)
// because on such a path the number of blacks used so far always equals L, and
// conversely the equalities telescope to L[b]-L[a].
//
// Greedy: among legal jumps take the farthest landing.  nxt[x] is therefore
// the largest legal y in (x, x+k]; the greedy path p0=a, p(i+1)=nxt[p(i)] has
// the property  p(i) = max{ position reachable from a with exactly i legal
// jumps }: nxt is non-decreasing in x (on good cells L is non-decreasing, and
// both candidate sets only grow with x), so by induction the maximum over the
// i-th reachable set is nxt of the previous maximum.  Hence the minimum number
// of jumps to reach b is the smallest j with p(j) >= b.  The last jump may be
// shortened to land exactly on b: b-p(j-1) <= p(j)-p(j-1) <= k, and p(j-1) is
// either in b's component or on the last (level preserving) cell before it, so
// L[b] = L[p(j-1)] and the shortened jump is still legal.
//
// Which black cells may be landings at all?  For a black x inside a gap with
// previous white p, next white w, d = w-p, t = ceil((x-p)/k) (the t-th block of
// k cells of the gap) the remaining crossing x -> w needs exactly (c-t+1) jumps
// (one per remaining block); those jumps have length <= k iff w-x <= (c-t+1)k.
// A black cell with t > c (gaps whose length is a multiple of k have such a
// last block) or with w-x > (c-t+1)k cannot be completed and is never used.
// Such cells are called bad; black cells inside a short zero run (d <= k) have
// c = 0 < t and are bad as well, as is any black cell without a white on both
// sides.  Restricting the greedy to good cells is safe (a bad cell has no
// continuation at all) and keeps nxt monotone.
//
// ---------------------------------------------------------------------------
// IMPLEMENTATION
// ---------------------------------------------------------------------------
// L, good and the "good black cells of level v" (they form one interval
// [gLo[v], gHi[v]]) are all O(n).  For every x the two candidates for nxt[x]
// are
//   * the farthest white y <= x+k whose level equals L[x] (one pointer into
//     the white list, monotone because x+k is scanned increasingly),
//   * the farthest good black y <= x+k of level L[x]+1, i.e.
//     min(x+k, gHi[L[x]+1]) when x+k >= gLo[L[x]+1].
// nxt is then binary-lifted (19 levels, one row per position) and each query needs only
//   - L[b]-L[a] blacks,
//   - the largest number of nxt steps that keeps the position < b, plus one.
// Queries with a > b are answered by mirroring the string (x -> n+1-x), which
// preserves the problem; the two passes reuse the same arrays.
//
// COMPLEXITY: O((n+q) log n) time, O(n log n) memory (the lifting table).
// ---------------------------------------------------------------------------
// ASCII only, C++14, standard I/O, 64-bit safe.

#include <cstdio>

static const int MAXN = 500005;
static const int LOG = 19;              /* 2^19 = 524288 > n, so 19 levels suffice */

static int n, q, K, T;
static char s[MAXN];
static int lvl[MAXN];
static int gLo[MAXN], gHi[MAXN];        /* good black cells per level */
static int wlist[MAXN], wcnt;
static int nxtp[MAXN];
static int up[MAXN][LOG];               /* [position][level] keeps a query's 19 entries in 2 cache lines */

static int qa[MAXN], qb[MAXN];
static int outB[MAXN], outJ[MAXN];

/* ---------- fast input / output ---------- */
static char ibuf[1 << 25];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) { if (c == -1) return 0; c = gc(); }
    int sg = 1;
    if (c == '-') { sg = -1; c = gc(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return v * sg;
}

static char obuf[1 << 22];
static int opos = 0;
static inline void flushOut() { fwrite(obuf, 1, opos, stdout); opos = 0; }
static inline void putInt(int v) {
    if (opos > (1 << 22) - 16) flushOut();
    if (v == 0) { obuf[opos++] = '0'; return; }
    if (v < 0) { obuf[opos++] = '-'; v = -v; }
    char t[12]; int c = 0;
    while (v) { t[c++] = (char)('0' + v % 10); v /= 10; }
    while (c) obuf[opos++] = t[--c];
}

/* ---------- build the level function and the "good" mask ---------- */
static void buildLevels() {
    for (int i = 0; i <= n; ++i) { lvl[i] = 0; gLo[i] = 1; gHi[i] = 0; }
    /* lvl of white cells: prefix sum of c over the gaps */
    int pre = 0, prev = 0;
    wcnt = 0;
    for (int i = 1; i <= n; ++i) {
        if (s[i] == '1') {
            if (prev) {
                int d = i - prev;
                if (d > K) pre += (d + K - 1) / K - 1;
            }
            lvl[i] = pre; prev = i; wlist[++wcnt] = i;
        } else {
            /* previous white always exists here for reachable cells; if not,
               lvl[0]=0 keeps the array defined and those cells are unreachable */
            lvl[i] = lvl[prev] + (i - prev + K - 1) / K;
        }
    }
    /* good black cells and, per level, the interval of good black cells */
    /* scan the zero runs: only runs whose length >= k are gaps */
    int i = 1;
    while (i <= n) {
        if (s[i] == '1') { ++i; continue; }
        int j = i;
        while (j <= n && s[j] == '0') ++j;
        /* run [i, j-1]; prev white = i-1 must exist, next white = j */
        if (i > 1 && j <= n) {
            int p = i - 1, w = j, d = w - p;
            int c = (d + K - 1) / K - 1;
            if (c >= 1) {
                for (int t = 1; t <= c; ++t) {
                    int v = lvl[p] + t;
                    int lo = p + (t - 1) * K + 1;
                    int hi = p + t * K; if (hi > w - 1) hi = w - 1;
                    int need = w - (c - t + 1) * K;
                    if (lo < need) lo = need;
                    if (lo <= hi) { gLo[v] = lo; gHi[v] = hi; }
                }
            }
        }
        i = j;
    }
}

/* ---------- nxt pointers + binary lifting ---------- */
static void buildNext() {
    int wp = 0;
    for (int x = 1; x <= n; ++x) {
        int lim = x + K; if (lim > n) lim = n;
        while (wp < wcnt && wlist[wp + 1] <= lim) ++wp;
        int cand = -1;
        if (wp > 0 && lvl[wlist[wp]] == lvl[x]) cand = wlist[wp];
        int v = lvl[x] + 1;
        if (v <= n && gLo[v] <= gHi[v] && gLo[v] <= lim) {
            int c2 = gHi[v] < lim ? gHi[v] : lim;
            if (c2 > cand) cand = c2;
        }
        if (cand <= x) cand = -1;
        nxtp[x] = cand;
    }
    nxtp[n] = -1;
    for (int x = 0; x <= n; ++x)
        for (int j = 0; j < LOG; ++j) up[x][j] = -1;
    for (int x = 1; x <= n; ++x) up[x][0] = nxtp[x];
    for (int j = 1; j < LOG; ++j)
        for (int x = 1; x <= n; ++x) {
            int y = up[x][j - 1];
            up[x][j] = (y < 0) ? -1 : up[y][j - 1];
        }
}

/* ---------- answer every query with a < b (after optional mirroring) ---------- */
static void runPass(int reversed) {
    if (reversed) {
        for (int i = 1; i <= n / 2; ++i) { char c = s[i]; s[i] = s[n + 1 - i]; s[n + 1 - i] = c; }
    }
    buildLevels();
    if (T == 1) buildNext();
    for (int idx = 0; idx < q; ++idx) {
        int a = qa[idx], b = qb[idx];
        int ok;
        if (!reversed) ok = (a < b); else ok = (a > b);
        if (!ok) continue;
        if (reversed) { a = n + 1 - a; b = n + 1 - b; }
        outB[idx] = lvl[b] - lvl[a];
        if (T == 1) {
            int x = a, cnt = 0;
            for (int j = LOG - 1; j >= 0; --j) {
                int y = up[x][j];
                if (y > 0 && y < b) { x = y; cnt += (1 << j); }
            }
            outJ[idx] = cnt + 1;
        }
    }
    if (reversed) {
        for (int i = 1; i <= n / 2; ++i) { char c = s[i]; s[i] = s[n + 1 - i]; s[n + 1 - i] = c; }
    }
}

int main() {
    readInt();                       /* c, test point id */
    n = readInt(); q = readInt(); K = readInt(); T = readInt();
    int c = gc();
    while (c != '0' && c != '1') { if (c == -1) return 0; c = gc(); }
    for (int i = 1; i <= n; ++i) { s[i] = (char)c; if (i < n) c = gc(); }
    s[n + 1] = 0;
    for (int i = 0; i < q; ++i) { qa[i] = readInt(); qb[i] = readInt(); }
    runPass(0);
    runPass(1);
    for (int i = 0; i < q; ++i) {
        putInt(outB[i]);
        if (T == 1) { obuf[opos++] = ' '; putInt(outJ[i]); }
        obuf[opos++] = '\n';
    }
    flushOut();
    return 0;
}
