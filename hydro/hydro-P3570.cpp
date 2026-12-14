/* ===========================================================================
   COCI 2021/2022, Contest #2, Task 5 "Osumnjiceni" (Suspects)
   Hydro: /p/loj-P3570   (LOJ #3570)   |   n, q <= 200000, 1s / 512MiB

   ---------------------------------------------------------------------------
   DERIVATION
   ---------------------------------------------------------------------------
   Suspect i has an unknown real height in the closed interval [L[i], R[i]].
   At most one suspect is the perpetrator (possibly none).

   1) Which lineups are legal?
      During a lineup the witnesses report the perpetrator's height h (that is
      all they can communicate), and the police must turn h into one suspect
      index.  That is possible for every possible h iff the ranges of the
      chosen suspects are PAIRWISE DISJOINT.  The statement demands the police
      be able to GUARANTEE distinct heights, which is exactly the same
      condition: two ranges that share a point can realise the same height.
      Hence a contiguous block [a,b] is usable iff
          L[x] > R[y] or L[y] > R[x]  for every a <= x < y <= b.
      (Official sample 3 confirms this reading: the four suspects 1..4 admit
      an injective choice of heights, yet the answer for [1,4] is 3, so mere
      feasibility of distinct heights is NOT the criterion; disjoint ranges
      are.)

   2) What does one lineup buy?
      With pairwise disjoint ranges the answer is either "the perpetrator is
      suspect x" (x in the lineup, identified uniquely) or "he is not among
      these".  So each lineup is an exact test of one legal block.

   3) Lower bound (adversary always says "not among these").
      That reply is always consistent with "there is no perpetrator".  After k
      lineups with blocks I_1..I_k every index in [p,q] \ (I_1 u ... u I_k) is
      still a possible perpetrator, and "no perpetrator" is possible too, so
      the police could not tell these cases apart.  Therefore the blocks must
      COVER [p,q] entirely:  [p,q] is contained in the union of the blocks.

   4) Upper bound.  Given legal blocks covering [p,q], run them one after
      another: the first block that reports a suspect names him, otherwise the
      answer is "none".  So

          answer(p,q) = minimum number of legal blocks covering [p,q].

   5) Shape of the answer.
      For a start i let far[i] = largest j >= i with [i,j] legal.  [i,j] legal
      implies [i,j-1] legal, so the legal right ends form a prefix, and it also
      implies [i+1,j] legal, hence far[] is non-decreasing.
      Greedy is optimal: a block covering p is some [a,b] with a <= p <= b; then
      [p,b] is legal as well (a subset of a legal block), so b <= far[p], and
      taking b = far[p] leaves the shortest remaining suffix.  Exchange
      argument => repeatedly jump  pos -> far[pos] + 1  and count the jumps.

   6) Computing far[] (two pointers + std::set).
      Keep the current window [i, j] inside a std::set keyed by (L, index).
      A window is legal iff its ranges are pairwise disjoint; such a set,
      ordered by L, is ordered by R as well, so a new interval [L[x], R[x]]
      conflicts with the window iff it conflicts with its two neighbours in the
      ordering: the successor (first interval with L >= L[x]) must satisfy
      L > R[x], and the predecessor must satisfy R < L[x].  When i advances we
      erase i; j never moves left (far[] is non-decreasing), so the total work
      is O(n log n).

   7) Queries.  Let next[i] = far[i] + 1 (next[i] > n means "past the end").
      The answer is the smallest k with next^k(p) > q, obtained with binary
      lifting in O(log n) per query.  Sentinel n+1 maps to itself.

   COMPLEXITY:  O((n + q) log n) time, O(n log n) memory.
   =========================================================================== */

#include <cstdio>
#include <vector>
#include <set>
#include <utility>

/* ------------------------------- fast input ------------------------------ */
static const int IBUF = 1 << 16;
static char inBuf[IBUF];
static int inPos = 0, inLen = 0;

static inline int gc() {
    if (inPos >= inLen) {
        inLen = (int)fread(inBuf, 1, IBUF, stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return (unsigned char)inBuf[inPos++];
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return v;
}

/* far[i] = largest j such that ranges L[i..j] are pairwise disjoint. */
static void computeFar(const std::vector<int> &L, const std::vector<int> &R,
                       int n, std::vector<int> &far) {
    far.assign(n + 1, 0);
    std::set<std::pair<int, int> > win;  /* (L[i], i), pairwise disjoint */
    int j = 0;                           /* current window is [i, j] */
    for (int i = 1; i <= n; ++i) {
        if (j < i) {                     /* window became empty: seed it */
            win.insert(std::make_pair(L[i], i));
            j = i;
        }
        while (j + 1 <= n) {
            int x = j + 1;
            bool ok = true;
            std::set<std::pair<int, int> >::iterator it =
                win.lower_bound(std::make_pair(L[x], -1));
            /* successor: smallest L >= L[x] */
            if (it != win.end() && it->first <= R[x]) ok = false;
            /* predecessor: largest L < L[x], its R must be < L[x] */
            if (ok && it != win.begin()) {
                std::set<std::pair<int, int> >::iterator pv = it;
                --pv;
                if (R[pv->second] >= L[x]) ok = false;
            }
            if (!ok) break;
            win.insert(std::make_pair(L[x], x));
            j = x;
        }
        far[i] = j;
        win.erase(std::make_pair(L[i], i));  /* slide the left end */
    }
}

/* Answers every query with binary lifting on next[i] = far[i] + 1. */
static void answerQueries(const std::vector<int> &far, int n,
                          const std::vector<std::pair<int, int> > &qs,
                          std::vector<int> &out) {
    int LOG = 1;
    while ((1 << LOG) <= n) ++LOG;       /* 2^LOG > n */
    std::vector<std::vector<int> > up(LOG + 1, std::vector<int>(n + 2, n + 1));
    for (int i = 1; i <= n; ++i) up[0][i] = far[i] + 1;
    up[0][n + 1] = n + 1;                /* past-the-end sentinel */
    for (int k = 1; k <= LOG; ++k)
        for (int i = 1; i <= n + 1; ++i) up[k][i] = up[k - 1][up[k - 1][i]];

    out.assign(qs.size(), 0);
    for (size_t t = 0; t < qs.size(); ++t) {
        int p = qs[t].first, q = qs[t].second;
        int cur = p, cnt = 0;
        for (int k = LOG; k >= 0; --k) {         /* jump while still <= q */
            int nx = up[k][cur];
            if (nx <= q) { cnt += (1 << k); cur = nx; }
        }
        out[t] = cnt + 1;                        /* the block that overshoots q */
    }
}

int main() {
    int n = readInt();
    std::vector<int> L(n + 1), R(n + 1);
    for (int i = 1; i <= n; ++i) { L[i] = readInt(); R[i] = readInt(); }

    std::vector<int> far;
    computeFar(L, R, n, far);

    int qn = readInt();
    std::vector<std::pair<int, int> > qs(qn);
    for (int t = 0; t < qn; ++t) {
        int p = readInt(), q = readInt();
        qs[t] = std::make_pair(p, q);
    }

    std::vector<int> ans;
    answerQueries(far, n, qs, ans);

    std::vector<char> obuf;
    obuf.reserve((size_t)qn * 8 + 16);
    for (int t = 0; t < qn; ++t) {
        char tmp[12];
        int len = 0, v = ans[t];
        if (v == 0) tmp[len++] = '0';
        while (v > 0) { tmp[len++] = (char)('0' + v % 10); v /= 10; }
        while (len > 0) obuf.push_back(tmp[--len]);
        obuf.push_back('\n');
    }
    if (!obuf.empty()) fwrite(&obuf[0], 1, obuf.size(), stdout);
    return 0;
}
