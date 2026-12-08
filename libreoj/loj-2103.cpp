// LibreOJ #2103 "Travel" (TJOI2015)
// displayId 2103, API problemId 2103, time limit 1000 ms, memory 256 MiB,
// checker = lines, no subtasks (one whole-test group). Live statistics on
// 2026-12-07: AC 194 / SUB 392 (49.49%). querySubmission(problemId=2103,
// submitter="Andrew_Oscar", takeCount=5) returned {"submissions":[]} right
// before this file was written, so this account had never tried the problem.
//
// MODEL
//   A tree, one price p[v] per vertex.  Each query is (a, b, w):
//     1) report the best profit obtainable by buying at some vertex x and
//        selling at a later vertex y of the simple path a -> b, i.e.
//        max over x before y of (p[y] - p[x]), and report 0 if that maximum
//        is negative (the statement says a loss is printed as 0);
//     2) then add w to p on every vertex of the path a -> b.
//   The direction matters: buying and selling order is fixed by the travel
//   direction a -> b.  The sample does not distinguish directions, so the
//   reading is taken directly from the statement ("buy in city A, resell to
//   city B" while travelling from a to b; "selling in the next city costs
//   the same as v", i.e. selling only ever happens after buying).
//
// ALGORITHM: heavy-light decomposition + lazy segment tree.
//
//   HLD gives, for every vertex, pos[v] with the property that every heavy
//   chain occupies a consecutive range of pos[] and the range is ordered from
//   the top of the chain downwards.  A path a -> b splits into O(log n) chain
//   ranges (CLRS-style HLD bound, since every jump goes to a parent of a
//   chain head and the subtree size at least doubles).
//
//   Each segment-tree node stores four values for its range:
//      mn  = minimum price in the range,
//      mx  = maximum price in the range,
//      lr  = best profit of a left-to-right trade inside the range,
//      rl  = best profit of a right-to-left trade inside the range.
//   Leaves: mn = mx = price, lr = rl = 0.
//
//   LEMMA 1 (merge).  For sequences A then B:
//       mn = min(A.mn, B.mn),  mx = max(A.mx, B.mx),
//       lr = max(A.lr, B.lr, B.mx - A.mn),
//       rl = max(A.rl, B.rl, A.mx - B.mn).
//   Proof.  A trading pair (x, y), x before y, lies either completely inside
//   A, completely inside B, or crosses the cut.  In the crossing case x is
//   the buy position in A and y the sell position in B; the best crossing
//   profit is max(B) - min(A) (choose them independently: the buy in A has
//   no constraint besides being before the cut, and likewise the sell in B).
//   The three cases are disjoint and exhaustive, so max of the three is
//   correct.  The same argument read backwards gives rl.  Therefore merge is
//   associative and exactly matches "concatenate sequences".
//
//   LEMMA 2 (reversal).  Reversing a sequence swaps lr and rl and keeps
//   mn, mx.  Proof.  In the reversed sequence b_i = a_{k+1-i}, a left-to-right
//   pair (i < j) is a right-to-left pair (k+1-j < k+1-i) of the original, so
//   lr(b) = rl(a), and symmetrically rl(b) = lr(a).
//
//   LEMMA 3 (range add).  Adding v to every element of a range adds v to mn
//   and mx and leaves lr, rl unchanged, because every difference p[y]-p[x]
//   inside the range is unchanged.  A lazy tag on a node keeps these four
//   values valid for the whole subtree of the node; pushing the tag to the
//   children and re-merging on the way out preserves the invariants.
//
//   LEMMA 4 (path assembly).  While climbing, keep
//     L = the part of the path already fixed on the a-side, in travel order
//         a -> ... -> (a chain head),
//     R = the part already fixed on the b-side, in travel order
//         (a chain head) -> ... -> b.
//   A chain range [pos[head], pos[u]] is stored top-down, i.e. head -> u;
//   walking from u upwards it must be read as u -> head, so it is merged into
//   L after reversal (Lemma 2).  A chain range on the b-side is stored
//   head -> v, which is already the travel order, so it is merged in front of
//   R.  The final same-chain range is handled the same way with the shallower
//   endpoint as the turning point.  Consecutive pieces share exactly one
//   endpoint, and the turning vertex (the LCA) is inserted by the last piece
//   exactly once, so the concatenation is the true path with no duplicated
//   vertex.  The answer is the lr value of merge(L, R).
//
//   LEMMA 5 (the 0 floor is the specification, not a hidden clamp).  The
//   statement says to print 0 instead of a negative profit.  Every segment
//   node is built with lr = rl = 0, and by Lemma 1 a node value is always
//   max(0, true best), so by induction on the merge tree every query result
//   already equals max(0, best path profit); no value is clamped or hidden at
//   output time.  If the whole path is decreasing, the printed answer is 0.
//
// COMPLEXITY: O((n + q) log^2 n) time (O(log n) chain pieces, O(log n) per
// segment-tree operation) and O(n) memory.  Prices are stored in 64-bit
// integers: initial prices are <= 100 but each query adds w to a whole path,
// so after q queries a price can be as large as 100 + q * max(w) and the
// answer can exceed 2^31 (the statement gives no bound on w).
//
// EDGE CASES: n = 1 (no edges, every query has a = b = 1 and answers 0);
// a = b (single-vertex path, answer 0); deep chains (the HLD build is
// iterative, no recursion, so n = 50000 chains cannot overflow the stack);
// ties in prices (differences 0 are legal and print 0).

#include <cstdio>
#include <cstdlib>

static const int MAXN = 50005;

static int n, q;
static long long price[MAXN];

static int eHead[MAXN], eNext[2 * MAXN], eTo[2 * MAXN], eCnt = 0;

static void addEdge(int u, int v) {
    eTo[eCnt] = v;
    eNext[eCnt] = eHead[u];
    eHead[u] = eCnt++;
}

static int par[MAXN], dep[MAXN], subSz[MAXN], heavy[MAXN];
static int chainHead[MAXN], pos[MAXN];
static long long baseVal[MAXN];
static int orderArr[MAXN], stkBuf[MAXN];

static void buildHLD() {
    int top = 0;
    stkBuf[top++] = 1;
    par[1] = 0;
    dep[1] = 0;
    int cnt = 0;
    while (top > 0) {
        int u = stkBuf[--top];
        orderArr[cnt++] = u;
        for (int e = eHead[u]; e != -1; e = eNext[e]) {
            int v = eTo[e];
            if (v == par[u]) continue;
            par[v] = u;
            dep[v] = dep[u] + 1;
            stkBuf[top++] = v;
        }
    }
    for (int i = n - 1; i >= 0; --i) {
        int u = orderArr[i];
        subSz[u] = 1;
        heavy[u] = 0;
        for (int e = eHead[u]; e != -1; e = eNext[e]) {
            int v = eTo[e];
            if (par[v] != u) continue;
            subSz[u] += subSz[v];
            if (heavy[u] == 0 || subSz[v] > subSz[heavy[u]]) heavy[u] = v;
        }
    }
    int cur = 0;
    for (int i = 0; i < n; ++i) {
        int u = orderArr[i];
        if (u == 1 || heavy[par[u]] != u) {
            for (int x = u; x != 0; x = heavy[x]) {
                chainHead[x] = u;
                pos[x] = cur;
                baseVal[cur] = price[x];
                ++cur;
            }
        }
    }
}

struct Node {
    long long mn, mx, lr, rl;
};

static Node tr[4 * MAXN];
static long long lazyTag[4 * MAXN];
static int segN;

static inline Node mergeNode(const Node &L, const Node &R) {
    Node r;
    r.mn = L.mn < R.mn ? L.mn : R.mn;
    r.mx = L.mx > R.mx ? L.mx : R.mx;
    long long best = L.lr > R.lr ? L.lr : R.lr;
    long long cross = R.mx - L.mn;
    if (cross > best) best = cross;
    r.lr = best;
    best = L.rl > R.rl ? L.rl : R.rl;
    cross = L.mx - R.mn;
    if (cross > best) best = cross;
    r.rl = best;
    return r;
}

static void buildSeg(int o, int l, int r) {
    lazyTag[o] = 0;
    if (l == r) {
        tr[o].mn = tr[o].mx = baseVal[l];
        tr[o].lr = tr[o].rl = 0;
        return;
    }
    int m = (l + r) >> 1;
    buildSeg(o << 1, l, m);
    buildSeg(o << 1 | 1, m + 1, r);
    tr[o] = mergeNode(tr[o << 1], tr[o << 1 | 1]);
}

static inline void applyAdd(int o, long long v) {
    tr[o].mn += v;
    tr[o].mx += v;
    lazyTag[o] += v;
}

static inline void pushDown(int o) {
    if (lazyTag[o] != 0) {
        applyAdd(o << 1, lazyTag[o]);
        applyAdd(o << 1 | 1, lazyTag[o]);
        lazyTag[o] = 0;
    }
}

static void rangeAdd(int o, int l, int r, int ql, int qr, long long v) {
    if (ql <= l && r <= qr) {
        applyAdd(o, v);
        return;
    }
    pushDown(o);
    int m = (l + r) >> 1;
    if (ql <= m) rangeAdd(o << 1, l, m, ql, qr, v);
    if (qr > m) rangeAdd(o << 1 | 1, m + 1, r, ql, qr, v);
    tr[o] = mergeNode(tr[o << 1], tr[o << 1 | 1]);
}

static bool qHas;
static Node qRes;

static void rangeQuery(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        if (!qHas) {
            qRes = tr[o];
            qHas = true;
        } else {
            qRes = mergeNode(qRes, tr[o]);
        }
        return;
    }
    pushDown(o);
    int m = (l + r) >> 1;
    if (ql <= m) rangeQuery(o << 1, l, m, ql, qr);
    if (qr > m) rangeQuery(o << 1 | 1, m + 1, r, ql, qr);
}

static Node pathQuery(int u, int v) {
    bool hasL = false, hasR = false;
    Node L, R;
    while (chainHead[u] != chainHead[v]) {
        if (dep[chainHead[u]] >= dep[chainHead[v]]) {
            qHas = false;
            rangeQuery(1, 0, segN - 1, pos[chainHead[u]], pos[u]);
            Node s = qRes;
            long long t = s.lr;
            s.lr = s.rl;
            s.rl = t;
            if (!hasL) {
                L = s;
                hasL = true;
            } else {
                L = mergeNode(L, s);
            }
            u = par[chainHead[u]];
        } else {
            qHas = false;
            rangeQuery(1, 0, segN - 1, pos[chainHead[v]], pos[v]);
            Node s = qRes;
            if (!hasR) {
                R = s;
                hasR = true;
            } else {
                R = mergeNode(s, R);
            }
            v = par[chainHead[v]];
        }
    }
    if (dep[u] >= dep[v]) {
        qHas = false;
        rangeQuery(1, 0, segN - 1, pos[v], pos[u]);
        Node s = qRes;
        long long t = s.lr;
        s.lr = s.rl;
        s.rl = t;
        if (!hasL) {
            L = s;
            hasL = true;
        } else {
            L = mergeNode(L, s);
        }
    } else {
        qHas = false;
        rangeQuery(1, 0, segN - 1, pos[u], pos[v]);
        Node s = qRes;
        if (!hasR) {
            R = s;
            hasR = true;
        } else {
            R = mergeNode(s, R);
        }
    }
    if (!hasL) return R;
    if (!hasR) return L;
    return mergeNode(L, R);
}

static void pathAdd(int u, int v, long long w) {
    while (chainHead[u] != chainHead[v]) {
        if (dep[chainHead[u]] >= dep[chainHead[v]]) {
            rangeAdd(1, 0, segN - 1, pos[chainHead[u]], pos[u], w);
            u = par[chainHead[u]];
        } else {
            rangeAdd(1, 0, segN - 1, pos[chainHead[v]], pos[v], w);
            v = par[chainHead[v]];
        }
    }
    if (dep[u] >= dep[v]) {
        rangeAdd(1, 0, segN - 1, pos[v], pos[u], w);
    } else {
        rangeAdd(1, 0, segN - 1, pos[u], pos[v], w);
    }
}

static char inBuf[1 << 16];
static int inLen = 0, inPos = 0;

static inline int readChar() {
    if (inPos == inLen) {
        inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return (unsigned char)inBuf[inPos++];
}

static long long readLL() {
    int c = readChar();
    while (c < '0' || c > '9') {
        if (c == -1) return 0;
        c = readChar();
    }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readChar();
    }
    return x;
}

int main() {
    n = (int)readLL();
    for (int i = 1; i <= n; ++i) price[i] = readLL();
    for (int i = 1; i <= n; ++i) eHead[i] = -1;
    for (int i = 1; i < n; ++i) {
        int x = (int)readLL();
        int y = (int)readLL();
        addEdge(x, y);
        addEdge(y, x);
    }
    buildHLD();
    segN = n;
    buildSeg(1, 0, segN - 1);
    q = (int)readLL();
    for (int i = 0; i < q; ++i) {
        int a = (int)readLL();
        int b = (int)readLL();
        long long w = readLL();
        Node res = pathQuery(a, b);
        printf("%lld\n", res.lr);
        pathAdd(a, b, w);
    }
    return 0;
}
