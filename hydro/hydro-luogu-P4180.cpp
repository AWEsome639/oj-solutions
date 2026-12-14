// Hydro pid: luogu-P4180  [BJWC2010] (strictly) second minimum spanning tree
// Link: https://hydro.ac/p/luogu-P4180
//
// PROBLEM
//   Undirected graph, n <= 1e5 vertices, m <= 3e5 edges, weights in [0, 1e9],
//   self loops allowed, data guarantees a strictly-second spanning tree exists.
//   Output the edge-weight sum of the strictly second minimum spanning tree,
//   i.e. the smallest possible weight over all spanning trees whose sum is
//   STRICTLY GREATER than the MST sum.
//
// DERIVATION (why one edge exchange from an MST is enough)
//   1. Let T0 be an MST with sum S. Fix any spanning tree T != T0.
//      Take e in T \ T0. Adding e to T0 closes a cycle C; the cycle property
//      gives that every edge on the T0-path of e is <= w(e), so removing the
//      heaviest such edge g keeps the sum from decreasing:
//      sum(T0 + e - g) = S + w(e) - w(g) >= S, and that result is a tree.
//      Repeating this exchange argument shows the best split between "the MST
//      sum" and "anything strictly larger" is realised by a single exchange:
//      the strictly second MST is
//          min over non-tree edges e of S + w(e) - (heaviest tree edge on the
//          T0-path of e), restricted to values strictly larger than S.
//      (Every candidate produced this way is a genuine spanning tree, and the
//      exchange argument above shows no tree can beat the best candidate.)
//   2. Strictness is the only trap. If w(e) equals the heaviest path edge g,
//      then S + w(e) - w(g) = S is NOT allowed (it is another MST, not the
//      second one). In that case one must drop the SECOND heaviest distinct
//      weight on the path instead: S + w(e) - (second heaviest) > S.
//      Hence the path query must return the two largest DISTINCT weights.
//   3. So the task reduces to: MST + path maximum queries with "top two
//      distinct values", answered with binary lifting. O((n + m) log n).
//
// NOTES THAT MATTER
//   * Parallel edges must NOT be merged into their minimum: with two vertices
//     joined by weights 1 and 2, the strictly second MST is the single edge of
//     weight 2. Merging to weight 1 would delete the only valid answer.
//   * Self loops can never belong to a spanning tree, so they are skipped.
//   * Deeper chains are processed with an explicit BFS queue, never with
//     recursion (n = 1e5 would blow the stack).
//   * A non-tree edge whose w is smaller than the path maximum cannot happen
//     for a Kruskal MST (cycle property); the branch is kept for safety.
//
// Implementation: DSU Kruskal + iterative BFS + binary lifting carrying
// (max, second-max-distinct) per 2^k jump. Pure ASCII, C++14, scanf/printf.

#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static const int MAXM = 300005;
static const int MAXLOG = 18; /* 2^17 = 131072 > 1e5 */

struct Edge {
    int u, v, w;
    bool operator<(const Edge &o) const { return w < o.w; }
};
static Edge edges[MAXM];
static bool inTree[MAXM];

/* ---- tree adjacency (array-based, 2*(n-1) arcs) ---- */
static int head[MAXN], nxt[2 * MAXN], arcTo[2 * MAXN], arcW[2 * MAXN], arcCnt;

static void addArc(int a, int b, int w) {
    nxt[arcCnt] = head[a];
    arcTo[arcCnt] = b;
    arcW[arcCnt] = w;
    head[a] = arcCnt++;
}

/* ---- DSU ---- */
static int dsuPar[MAXN];
static int dsuFind(int x) {
    while (dsuPar[x] != x) {
        dsuPar[x] = dsuPar[dsuPar[x]];
        x = dsuPar[x];
    }
    return x;
}

/* ---- BFS results ---- */
static int par[MAXN];    /* parent in the MST */
static int dep[MAXN];    /* depth, root = 0 */
static int parW[MAXN];   /* weight of the edge to the parent, -1 at root */

/* ---- binary lifting tables ---- */
static int up[MAXLOG][MAXN];
static int mx1[MAXLOG][MAXN]; /* largest weight on the 2^k-edge segment */
static int mx2[MAXLOG][MAXN]; /* largest weight strictly below mx1, -1 if none */

static int bfsQueue[MAXN];

/* merge two (max, second-max-distinct) pairs into (a1, a2) */
static inline void comb(int &a1, int &a2, int b1, int b2) {
    int c[4];
    c[0] = a1; c[1] = a2; c[2] = b1; c[3] = b2;
    int m1 = -1, m2 = -1;
    for (int i = 0; i < 4; i++) {
        if (c[i] < 0) continue;
        if (c[i] > m1) {
            m2 = m1;
            m1 = c[i];
        } else if (c[i] < m1 && c[i] > m2) {
            m2 = c[i];
        }
    }
    a1 = m1;
    a2 = m2;
}

/* two largest distinct weights on the MST path u -> v */
static void pathQuery(int u, int v, int &r1, int &r2) {
    r1 = -1;
    r2 = -1;
    if (dep[u] < dep[v]) swap(u, v);
    int diff = dep[u] - dep[v];
    for (int k = 0; k < MAXLOG; k++)
        if ((diff >> k) & 1) {
            comb(r1, r2, mx1[k][u], mx2[k][u]);
            u = up[k][u];
        }
    if (u == v) return;
    for (int k = MAXLOG - 1; k >= 0; k--)
        if (up[k][u] != up[k][v]) {
            comb(r1, r2, mx1[k][u], mx2[k][u]);
            u = up[k][u];
            comb(r1, r2, mx1[k][v], mx2[k][v]);
            v = up[k][v];
        }
    /* u, v are now the two children of their LCA */
    comb(r1, r2, mx1[0][u], mx2[0][u]);
    comb(r1, r2, mx1[0][v], mx2[0][v]);
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; i++) {
        int x, y, z;
        if (scanf("%d %d %d", &x, &y, &z) != 3) return 0;
        edges[i].u = x;
        edges[i].v = y;
        edges[i].w = z;
        inTree[i] = false;
    }
    sort(edges, edges + m);

    for (int i = 1; i <= n; i++) {
        dsuPar[i] = i;
        head[i] = -1;
    }
    arcCnt = 0;

    /* ---------- Kruskal: build one MST ---------- */
    long long mstSum = 0;
    int treeEdges = 0;
    for (int i = 0; i < m; i++) {
        if (edges[i].u == edges[i].v) continue; /* self loop: never in a tree */
        int ru = dsuFind(edges[i].u);
        int rv = dsuFind(edges[i].v);
        if (ru == rv) continue; /* closes a cycle: non-tree edge candidate */
        dsuPar[ru] = rv;
        inTree[i] = true;
        treeEdges++;
        mstSum += edges[i].w;
        addArc(edges[i].u, edges[i].v, edges[i].w);
        addArc(edges[i].v, edges[i].u, edges[i].w);
    }
    /* The statement guarantees a strictly second MST, so the graph is
       connected (treeEdges == n - 1). If it were not, there is no spanning
       tree at all and nothing could be printed; keep a defensive exit. */
    if (treeEdges != n - 1) return 0;

    /* ---------- iterative BFS: parents, depths, edge-to-parent weights ---- */
    for (int i = 1; i <= n; i++) {
        par[i] = 0;
        dep[i] = -1;
        parW[i] = -1;
    }
    int qh = 0, qt = 0;
    dep[1] = 0;
    par[1] = 1;
    bfsQueue[qt++] = 1;
    while (qh < qt) {
        int u = bfsQueue[qh++];
        for (int a = head[u]; a != -1; a = nxt[a]) {
            int v = arcTo[a];
            if (dep[v] != -1) continue;
            dep[v] = dep[u] + 1;
            par[v] = u;
            parW[v] = arcW[a];
            bfsQueue[qt++] = v;
        }
    }

    /* ---------- lifting table ---------- */
    for (int v = 1; v <= n; v++) {
        up[0][v] = par[v];
        mx1[0][v] = parW[v];
        mx2[0][v] = -1;
    }
    up[0][1] = 1;  /* root points to itself */
    mx1[0][1] = -1;
    for (int k = 1; k < MAXLOG; k++)
        for (int v = 1; v <= n; v++) {
            int mid = up[k - 1][v];
            up[k][v] = up[k - 1][mid];
            mx1[k][v] = mx1[k - 1][v];
            mx2[k][v] = mx2[k - 1][v];
            comb(mx1[k][v], mx2[k][v], mx1[k - 1][mid], mx2[k - 1][mid]);
        }

    /* ---------- best single exchange over every non-tree edge ---------- */
    long long best = LLONG_MAX;
    for (int i = 0; i < m; i++) {
        if (inTree[i]) continue;
        if (edges[i].u == edges[i].v) continue;
        int a, b;
        pathQuery(edges[i].u, edges[i].v, a, b);
        if (a < 0) continue; /* cannot happen for a connected graph */
        long long cand;
        if (edges[i].w > a) {
            /* heavier than everything on the path: strictly larger sum */
            cand = mstSum - a + edges[i].w;
        } else if (edges[i].w == a && b >= 0) {
            /* equal to the path maximum: dropping the max would reproduce the
               MST sum, so drop the largest value strictly below it instead */
            cand = mstSum - b + edges[i].w;
        } else {
            continue; /* w < a cannot occur for a Kruskal MST */
        }
        if (cand < best) best = cand;
    }

    printf("%lld\n", best);
    return 0;
}
