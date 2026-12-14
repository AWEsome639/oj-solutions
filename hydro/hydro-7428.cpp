/*
 * Hydro 7428 (luogu#P3398) "Hamster looks for sugar"
 * ------------------------------------------------------------------
 * Given a tree with n <= 1e5 and q <= 1e5 queries (a,b,c,d), decide
 * whether the simple path a--b and the simple path c--d share at
 * least one vertex.  Single test case, q output lines.
 *
 * THEOREM (path intersection criterion)
 *   Let x = LCA(a,b), y = LCA(c,d).
 *   P(a,b) and P(c,d) intersect  <=>  x is on P(c,d)  or  y is on P(a,b).
 *
 * Proof.
 *  (<=) obvious.
 *  (=>) Assume p is a common vertex.  P(a,b) is the union of the two
 *       arms [a..x] and [x..b]; pick the arm that contains p.  By
 *       symmetry of the pair (a,b) let p be on [x..b], i.e. x is an
 *       ancestor of p and p is an ancestor of b.  Likewise, by symmetry
 *       of (c,d), let p be on [y..d]: y is an ancestor of p and p is an
 *       ancestor of d.
 *       Both x and y are ancestors of p, so they are comparable.
 *       - If depth(x) >= depth(y): y is an ancestor of x, and
 *         x is an ancestor of b through p, hence x lies on P(y,d),
 *         which is a sub-path of P(c,d).  So x is on P(c,d).
 *       - If depth(y) >  depth(x): symmetrically x is an ancestor of y,
 *         and y lies on P(x,b), a sub-path of P(a,b).  So y is on P(a,b).
 *       Either way one of the two tested conditions holds.            QED
 *
 * "z is on P(u,v)" is tested in O(1) after one LCA:
 *   z is an ancestor of u or v,  AND  LCA(u,v) is an ancestor of z.
 * (The first clause puts z on one of the two root-wards chains, the
 *  second one cuts the chain at the LCA.  Both together <=> z in P(u,v).)
 *
 * Ancestor tests use an iterative DFS Euler interval [tin,tout]:
 *   u is an ancestor of v  <=>  tin[u] <= tin[v] && tout[v] <= tout[u].
 * Vertex 0 is a virtual parent of the root with interval [0, n+1], so it
 * counts as an ancestor of every vertex; that makes the binary-lifting
 * LCA loop safe without extra null checks.
 *
 * Complexity: O((n + q) log n) time (2 LCA calls per query), O(n log n)
 * memory.  Everything is iterative (explicit DFS stack, binary lifting),
 * so a 1e5-vertex chain cannot overflow the call stack.
 * Input with scanf only (no hand-written fread); output buffered.
 */
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100000 + 5;
static const int MAXLOG = 18;          /* 2^17 = 131072 > 1e5 */

int n, qn;
int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], ec;

int par_[MAXN], dep_[MAXN];
int tin_[MAXN], tout_[MAXN], timer_;
int order_[MAXN], ordcnt;
int up_[MAXLOG][MAXN];

inline void addEdge(int u, int v) {
    to[++ec] = v; nxt[ec] = head[u]; head[u] = ec;
}

/* iterative DFS: parent, depth, tin/tout, preorder list */
static void build(void) {
    int st_[MAXN], it_[MAXN];
    int top = 0;
    timer_ = 0; ordcnt = 0;
    par_[1] = 0; dep_[1] = 0;
    tin_[1] = ++timer_; order_[++ordcnt] = 1;
    st_[++top] = 1; it_[1] = head[1];
    while (top > 0) {
        int u = st_[top];
        int e = it_[u];
        if (e) {
            it_[u] = nxt[e];
            int v = to[e];
            if (v == par_[u]) continue;      /* skip the edge back to parent */
            par_[v] = u; dep_[v] = dep_[u] + 1;
            tin_[v] = ++timer_; order_[++ordcnt] = v;
            st_[++top] = v; it_[v] = head[v];
        } else {
            tout_[u] = timer_;               /* max tin inside subtree(u) */
            --top;
        }
    }
    for (int v = 0; v <= n; ++v) up_[0][v] = par_[v];
    for (int k = 1; k < MAXLOG; ++k) up_[k][0] = 0;
    /* preorder is parent-before-child, so ancestors are already filled */
    for (int k = 1; k < MAXLOG; ++k)
        for (int i = 1; i <= ordcnt; ++i) {
            int v = order_[i];
            up_[k][v] = up_[k - 1][up_[k - 1][v]];
        }
    tin_[0] = 0; tout_[0] = n + 1;           /* 0 is ancestor of everybody */
}

static inline bool isAnc(int u, int v) {
    return tin_[u] <= tin_[v] && tout_[v] <= tout_[u];
}

static int lca(int u, int v) {
    if (isAnc(u, v)) return u;
    if (isAnc(v, u)) return v;
    for (int k = MAXLOG - 1; k >= 0; --k) {
        int a = up_[k][u];
        if (!isAnc(a, v)) u = a;
    }
    return up_[0][u];
}

/* z on P(u,v);  w must be lca(u,v) */
static inline bool onPath(int z, int u, int v, int w) {
    return (isAnc(z, u) || isAnc(z, v)) && isAnc(w, z);
}

int main(void) {
    if (scanf("%d %d", &n, &qn) != 2) return 0;
    for (int i = 1; i <= n; ++i) head[i] = 0;
    ec = 0;
    for (int i = 1; i < n; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        addEdge(u, v); addEdge(v, u);
    }
    build();

    string out;
    out.reserve((size_t)qn * 2 + 2);
    for (int i = 0; i < qn; ++i) {
        int a, b, c, d;
        scanf("%d %d %d %d", &a, &b, &c, &d);
        int x = lca(a, b);
        int y = lca(c, d);
        bool meet = onPath(x, c, d, y) || onPath(y, a, b, x);
        out.push_back(meet ? 'Y' : 'N');
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
