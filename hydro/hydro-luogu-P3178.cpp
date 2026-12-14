/* Hydro luogu#P3178 [HAOI2015] Tree Operations
 *
 * Operations on a rooted tree (root = 1):
 *   1 x a : add a to node x
 *   2 x a : add a to every node in the subtree of x
 *   3 x   : print the sum of weights on the path root -> x
 *
 * Derivation
 * ----------
 * Heavy-light decomposition maps every chain to a contiguous range of
 * DFS order, and the heavy-first DFS order also makes every subtree a
 * contiguous range.  Thus:
 *   - subtree add = range add on [dfn[x], dfn[x] + sz[x] - 1]
 *   - root-path sum = sum of O(log n) chain prefixes
 * A segment tree with lazy range-add / range-sum supports both in
 * O(log^2 n) per operation.
 *
 * The tree can be a chain of 10^5 nodes, so both DFS passes are
 * iterative; no recursion is used on the tree.
 *
 * Bound check: each weight starts with |w| <= 10^6 and at most 10^5
 * additions of |a| <= 10^6 occur, so one weight is bounded by about
 * 10^11.  A path has at most 10^5 nodes, so a query sum is bounded by
 * about 10^16, which fits in signed 64-bit (9.22 * 10^18).
 */

#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100000 + 5;

int n, m;
int head[MAXN], nxt[MAXN * 2], to[MAXN * 2], ecnt;

int fa[MAXN], dep[MAXN], sz[MAXN], heavy[MAXN];
int dfn[MAXN], top[MAXN], rev[MAXN], timer;
int order[MAXN], stk[MAXN];

long long weight[MAXN];
long long segSum[MAXN * 4], segLazy[MAXN * 4];

static inline void addEdge(int u, int v) {
    ++ecnt;
    to[ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

/* First pass: parent/depth/order, then sizes and heavy child backwards. */
static void buildTree(void) {
    int cnt = 0, sp = 0;
    stk[++sp] = 1;
    fa[1] = 0;
    dep[1] = 0;
    while (sp > 0) {
        int u = stk[sp--];
        order[++cnt] = u;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == fa[u]) continue;
            fa[v] = u;
            dep[v] = dep[u] + 1;
            stk[++sp] = v;
        }
    }
    for (int i = 1; i <= n; ++i) {
        sz[i] = 1;
        heavy[i] = 0;
    }
    for (int i = n; i >= 1; --i) {
        int u = order[i];
        int p = fa[u];
        if (p != 0) {
            sz[p] += sz[u];
            if (heavy[p] == 0 || sz[u] > sz[heavy[p]]) heavy[p] = u;
        }
    }
}

/* Second pass: heavy-first preorder, iterative.  This assigns dfn so that
 * chains and subtrees are both contiguous. */
static void decompose(void) {
    int sp = 0;
    timer = 0;
    top[1] = 1;
    stk[++sp] = 1;
    while (sp > 0) {
        int u = stk[sp--];
        dfn[u] = ++timer;
        rev[timer] = u;
        /* Light children first, heavy child last, so the heavy child is
         * popped first and the chain stays contiguous. */
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == fa[u] || v == heavy[u]) continue;
            top[v] = v;
            stk[++sp] = v;
        }
        if (heavy[u] != 0) {
            top[heavy[u]] = top[u];
            stk[++sp] = heavy[u];
        }
    }
}

static void buildSeg(int o, int l, int r) {
    segLazy[o] = 0;
    if (l == r) {
        segSum[o] = weight[rev[l]];
        return;
    }
    int mid = (l + r) >> 1;
    buildSeg(o << 1, l, mid);
    buildSeg(o << 1 | 1, mid + 1, r);
    segSum[o] = segSum[o << 1] + segSum[o << 1 | 1];
}

static inline void applyTag(int o, int l, int r, long long v) {
    segSum[o] += v * (long long)(r - l + 1);
    segLazy[o] += v;
}

static inline void pushDown(int o, int l, int r) {
    if (segLazy[o] != 0) {
        int mid = (l + r) >> 1;
        applyTag(o << 1, l, mid, segLazy[o]);
        applyTag(o << 1 | 1, mid + 1, r, segLazy[o]);
        segLazy[o] = 0;
    }
}

static void rangeAdd(int o, int l, int r, int ql, int qr, long long v) {
    if (ql <= l && r <= qr) {
        applyTag(o, l, r, v);
        return;
    }
    pushDown(o, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) rangeAdd(o << 1, l, mid, ql, qr, v);
    if (qr > mid) rangeAdd(o << 1 | 1, mid + 1, r, ql, qr, v);
    segSum[o] = segSum[o << 1] + segSum[o << 1 | 1];
}

static long long rangeSum(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return segSum[o];
    pushDown(o, l, r);
    int mid = (l + r) >> 1;
    long long res = 0;
    if (ql <= mid) res += rangeSum(o << 1, l, mid, ql, qr);
    if (qr > mid) res += rangeSum(o << 1 | 1, mid + 1, r, ql, qr);
    return res;
}

static long long pathSum(int x) {
    long long res = 0;
    while (x != 0) {
        res += rangeSum(1, 1, n, dfn[top[x]], dfn[x]);
        x = fa[top[x]];
    }
    return res;
}

int main(void) {
    if (scanf("%d%d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) scanf("%lld", &weight[i]);
    for (int i = 1; i < n; ++i) {
        int u, v;
        scanf("%d%d", &u, &v);
        addEdge(u, v);
        addEdge(v, u);
    }
    buildTree();
    decompose();
    buildSeg(1, 1, n);

    for (int i = 0; i < m; ++i) {
        int type, x;
        scanf("%d%d", &type, &x);
        if (type == 1) {
            long long a;
            scanf("%lld", &a);
            rangeAdd(1, 1, n, dfn[x], dfn[x], a);
        } else if (type == 2) {
            long long a;
            scanf("%lld", &a);
            rangeAdd(1, 1, n, dfn[x], dfn[x] + sz[x] - 1, a);
        } else {
            printf("%lld\n", pathSum(x));
        }
    }
    return 0;
}
