/*
 * Hydro 7254 / luogu P3224  [HNOI2012] Foreverland  (islands + importance ranks)
 *
 * Statement (translated): n islands, island i has a unique importance rank
 * p[i] in 1..n.  Bridges connect islands.  Operations:
 *   B x y : build a bridge between x and y (ignored if already connected)
 *   Q x k : output the id of the island with the k-th SMALLEST importance
 *           rank inside x's connected component, or -1 if the component has
 *           fewer than k islands.
 *
 * Model: the components are dynamic sets of (importance -> island id) with
 * only "merge two sets" and "k-th order statistic" queries.  A randomized
 * treap keyed by importance supports both; since the keys are distinct (p is
 * a permutation) the sets are merged by treap union, not by inserting nodes
 * one at a time:
 *
 *   unite(a,b): keep the root with the larger random priority (say a), split
 *   b by key[a] into bl (< key[a]) and br (> key[a]), then recursively unite
 *   a's left child with bl and a's right child with br.  Every key appears in
 *   exactly one tree, so the split has no tie case.  The expected cost of a
 *   union is O(m log(n/m)) (m = smaller set), hence O(n log n) over all
 *   merges, and the expected depth stays O(log n).
 *
 * The DSU representative owns the treap root of its component.  A query is
 * one DSU find plus one iterative descent for the k-th element.
 *
 * Complexity: O((n + q) log n) expected time, O(n) memory.  The k-th query
 * descent is iterative; treap recursion depth is the treap height (expected
 * <= ~60 for n = 1e5), never O(n).
 */
#include <cstdio>
#include <cstdint>
#include <algorithm>
using namespace std;

static const int MAXN = 100005;

static int lc[MAXN], rc[MAXN], sz[MAXN];
static int keyv[MAXN], isl[MAXN];   /* keyv = importance rank, isl = island id */
static uint64_t pri[MAXN];          /* max-heap priority */
static int rootOf[MAXN];            /* treap root of the DSU component */
static int par[MAXN];               /* DSU parent */
static int dsuSz[MAXN];             /* DSU component size (union by size) */

/* splitmix64: deterministic, high quality, no <random> overhead. */
static uint64_t rngState = 0x9E3779B97F4A7C15ULL;
static uint64_t nextRand() {
    uint64_t z = (rngState += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
}

static void pull(int t) {
    sz[t] = sz[lc[t]] + sz[rc[t]] + 1;
}

/* a = nodes with key < k, b = nodes with key > k.  k is the key of a node
 * that lives outside the tree being split, so equality cannot occur. */
static void splitLt(int t, int k, int &a, int &b) {
    if (!t) { a = b = 0; return; }
    if (keyv[t] < k) {
        a = t;
        splitLt(rc[t], k, rc[t], b);
        pull(a);
    } else {
        b = t;
        splitLt(lc[t], k, a, lc[t]);
        pull(b);
    }
}

/* Merge two treaps whose key sets are disjoint.  Expected O(m log(n/m)). */
static int unite(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (pri[a] < pri[b]) swap(a, b);   /* a becomes the root */
    int bl, br;
    splitLt(b, keyv[a], bl, br);
    lc[a] = unite(lc[a], bl);
    rc[a] = unite(rc[a], br);
    pull(a);
    return a;
}

/* k-th smallest (1-based), iterative descent.  k must be in [1, sz[t]]. */
static int kth(int t, int k) {
    while (t) {
        int ls = sz[lc[t]];
        if (k <= ls) {
            t = lc[t];
        } else if (k == ls + 1) {
            return t;
        } else {
            k -= ls + 1;
            t = rc[t];
        }
    }
    return 0;   /* unreachable for valid k */
}

static int findSet(int x) {
    int r = x;
    while (par[r] != r) r = par[r];
    while (par[x] != x) {
        int nx = par[x];
        par[x] = r;
        x = nx;
    }
    return r;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) {
        int p;
        scanf("%d", &p);
        keyv[i] = p;
        isl[i] = i;
        sz[i] = 1;
        lc[i] = rc[i] = 0;
        pri[i] = nextRand();
        rootOf[i] = i;
        par[i] = i;
        dsuSz[i] = 1;
    }
    for (int e = 0; e < m; ++e) {
        int x, y;
        scanf("%d %d", &x, &y);
        int rx = findSet(x), ry = findSet(y);
        if (rx != ry) {
            if (dsuSz[rx] < dsuSz[ry]) swap(rx, ry);
            rootOf[rx] = unite(rootOf[rx], rootOf[ry]);
            par[ry] = rx;
            dsuSz[rx] += dsuSz[ry];
        }
    }
    int q;
    scanf("%d", &q);
    char op;
    for (int i = 0; i < q; ++i) {
        int x, y;
        scanf(" %c %d %d", &op, &x, &y);
        if (op == 'B') {
            int rx = findSet(x), ry = findSet(y);
            if (rx != ry) {
                if (dsuSz[rx] < dsuSz[ry]) swap(rx, ry);
                rootOf[rx] = unite(rootOf[rx], rootOf[ry]);
                par[ry] = rx;
                dsuSz[rx] += dsuSz[ry];
            }
        } else { /* 'Q' */
            int r = findSet(x);
            if (y > sz[rootOf[r]]) {
                printf("-1\n");
            } else {
                printf("%d\n", isl[kth(rootOf[r], y)]);
            }
        }
    }
    return 0;
}
