/* Hydro 10389  "StOI-1" tree queries  (original: luogu P6374)
 *
 * Task: unrooted tree, q queries (a,b,c). For how many nodes i does
 *       "LCA of a and b when the tree is rooted at i" equal c?
 *
 * DERIVATION
 * ----------
 * Fact 1. Root the tree at i. The paths i->a and i->b share a common prefix
 *         and split at the node v where the walk toward a and the walk toward
 *         b separate. That v is an ancestor of both a and b, so v is their
 *         LCA, and v lies on path(a,b). Conversely every point of path(a,b)
 *         reachable "from the i side" is on that shared prefix. Hence
 *
 *            LCA_i(a,b) = the unique point of path(a,b) closest to i
 *                       = projection of i onto path(a,b).
 *
 * Fact 2. Fix (a,b). For a node c on path(a,b), the nodes i whose projection
 *         onto path(a,b) is exactly c are precisely those in the component of
 *         c that remains after deleting the path edges incident to c, i.e.
 *            - the edge c->neighbour toward a   (delete it unless c == a),
 *            - the edge c->neighbour toward b   (delete it unless c == b).
 *         The component of c after those 1 or 2 cuts is the answer.
 *
 * Fact 3. If c is not on path(a,b) the answer is 0. If a == b then
 *         LCA_i(a,a) = a for every root i, so the answer is n when c == a
 *         and 0 otherwise.
 *
 * COMPONENT SIZE (tree rooted once at 1)
 *   For a directed edge u-v, the size of the component containing v after
 *   removing the edge is
 *        sz[v]      if v is a child of u in the root-1 tree,
 *        n - sz[u]  if v is the parent of u.
 *
 * NEIGHBOUR ON A PATH (tree rooted once at 1)
 *   neighbour of c on the path c->x:
 *      c is an ancestor of x  -> the ancestor of x one level below c
 *      otherwise              -> parent[c]
 *
 * So the answer is  n  minus one or two component sizes. All work is done in
 * the single root-1 tree: O((n+q) log n) time, O(n log n) memory.
 *
 * Everything (BFS, sizes, lifting table) is ITERATIVE: a path-shaped tree of
 * 5*10^5 nodes would blow any recursive DFS on the default stack.
 */
#include <cstdio>
#include <algorithm>
using namespace std;

static const int MAXN = 500005;
static const int LOG = 20; /* 2^19 = 524288 > 5*10^5-1, so 20 levels cover every jump */

static int n, m;

/* adjacency as flat arrays: head/nxt/to, 2*(n-1) arcs */
static int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], ecnt;

static int up[LOG][MAXN];   /* up[0] = parent, up[k] = 2^k-th ancestor */
static int dep[MAXN], sz[MAXN], ord[MAXN];

static void add_edge(int u, int v) {
    ++ecnt;
    to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt;
}

/* iterative BFS from 1: parents, depths, and BFS order (parent before child) */
static void build(void) {
    int qh = 0, qt = 0;
    ord[qt++] = 1;
    up[0][1] = 0;
    dep[1] = 0;
    while (qh < qt) {
        int u = ord[qh++];
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == up[0][u]) continue;
            up[0][v] = u;
            dep[v] = dep[u] + 1;
            ord[qt++] = v;
        }
    }
    /* subtree sizes: reverse BFS order visits children before parents */
    for (int i = 1; i <= n; ++i) sz[i] = 1;
    for (int i = n - 1; i >= 1; --i) {
        int u = ord[i];
        sz[up[0][u]] += sz[u];
    }
    /* lifting table */
    for (int k = 1; k < LOG; ++k) {
        int *cur = up[k], *prev = up[k - 1];
        for (int v = 1; v <= n; ++v) cur[v] = prev[prev[v]];
    }
}

static inline int jump(int v, int d) {
    for (int k = 0; d > 0; ++k, d >>= 1)
        if (d & 1) v = up[k][v];
    return v;
}

static inline int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    u = jump(u, dep[u] - dep[v]);
    if (u == v) return u;
    for (int k = LOG - 1; k >= 0; --k)
        if (up[k][u] != up[k][v]) { u = up[k][u]; v = up[k][v]; }
    return up[0][u];
}

/* sized component containing v after cutting the edge u-v */
static inline int comp(int u, int v) {
    return (up[0][v] == u) ? sz[v] : n - sz[u];
}

int main(void) {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i < n; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        add_edge(a, b);
        add_edge(b, a);
    }
    build();
    for (int qi = 0; qi < m; ++qi) {
        int a, b, c;
        scanf("%d %d %d", &a, &b, &c);
        int ans;
        if (a == b) {
            ans = (c == a) ? n : 0;              /* LCA_i(a,a) = a always */
        } else {
            int lab = lca(a, b);
            int lac = lca(a, c);
            int lbc = lca(b, c);
            long long dab = dep[a] + dep[b] - 2LL * dep[lab];
            long long dac = dep[a] + dep[c] - 2LL * dep[lac];
            long long dbc = dep[b] + dep[c] - 2LL * dep[lbc];
            if (dac + dbc != dab) {
                ans = 0;                          /* c not on path(a,b) */
            } else {
                ans = n;
                if (c != a) {
                    /* neighbour of c toward a */
                    int nb = (lac == c) ? jump(a, dep[a] - dep[c] - 1) : up[0][c];
                    ans -= comp(c, nb);
                }
                if (c != b) {
                    int nb = (lbc == c) ? jump(b, dep[b] - dep[c] - 1) : up[0][c];
                    ans -= comp(c, nb);
                }
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}
