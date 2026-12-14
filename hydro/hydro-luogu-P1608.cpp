// luogu#P1608 Path Counting   (Hydro pid luogu-P1608 / ID 5666)
//
// Statement (condensed, verbatim-checked against the Hydro statement page):
//   N towns, E DIRECTED roads, road i->j costs C. 1 <= I,J <= N, I != J,
//   1 <= C <= 10, N <= 2000, E <= N*(N-1).  The edge list MAY CONTAIN DUPLICATES.
//   Output: "mincost count" of the cheapest 1 -> N routes; count <= 2^30.
//   Two routes are different iff the same length and the vertex-number sequence
//   differs.  If N is unreachable from 1, print exactly "No answer".
//   Sample: 5 4 / 1 5 4 / 1 2 2 / 2 5 2 / 4 1 1  ->  4 2
//
// Derivation.
//
// 1) Duplicate (parallel) edges.  The statement says a route is identified by its
//    VERTEX SEQUENCE, so two parallel edges u->v are the SAME single step.  Hence
//    the graph used for search must be the simple graph on the pairs (u,v), and a
//    pair keeps only its MINIMUM cost: a heavier parallel edge can never lie on a
//    shortest route, because swapping it for the cheapest parallel edge gives a
//    strictly shorter walk with the same vertex sequence.  (Forgetting this merge
//    is the classic WA on this problem: it multiplies the count by the number of
//    parallel copies.  See the negative control below.)
//
// 2) All costs are >= 1, so every shortest route is a simple path: no zero-cost
//    cycle can exist.  Therefore "number of shortest routes" is a plain path
//    count over the shortest-path DAG, and no cycle/overflow bookkeeping is needed
//    beyond the useful-node bound derived in (4).
//
// 3) Graphs with E up to N(N-1) are DENSE, so a matrix + O(N^2) Dijkstra is both
//    the cheapest and the cache-friendliest choice: N^2 = 4e6 byte cells, and the
//    matrix is addressable as one flat array (row u = w + u*n).  Costs fit in a
//    unsigned char (1..10, 0 = "no edge"), so the whole graph is 4 MB.
//
// 4) Counting.  Let d1[v] = dist(1,v) and dN[v] = dist(v,N) (second Dijkstra on
//    the reversed graph).  v lies on SOME shortest 1->N route iff
//        d1[v] + dN[v] == d1[N]                                    ("useful")
//    because d1[v]+dN[v] >= d1[N] always, with equality exactly when a shortest
//    1->N route passes through v.
//    Count in increasing d1 order (the Dijkstra pop order).  For a finalized u
//    every shortest prefix 1->u is already counted, and every shortest-route
//    predecessor of a useful node is itself useful:
//        d1[u] + dN[u] <= d1[u] + (w(u,v) + dN[v]) = d1[v] + dN[v] = d1[N],
//    so equality holds and u is useful too.  Thus
//        cnt[v] += cnt[u]   whenever  useful[v] && d1[u] + w(u,v) == d1[v]
//    over the pop order counts each vertex sequence exactly once.
//
//    Bound (no overflow): every shortest 1->v route with v useful extends to a
//    shortest 1->N route, and distinct prefixes stay distinct after extension,
//    so cnt[v] <= cnt[N] <= 2^30 for all useful v.  Counts are thus exact in
//    64-bit, and the final print is guaranteed to fit the stated bound.
//    (Nodes outside the useful set are never counted, which is what makes the
//    bound valid -- their counts are unbounded and irrelevant.)
//
// Complexity.  Read O(E); two O(N^2) Dijkstras; one O(N^2) counting sweep;
// memory O(N^2) bytes (2 matrices = 8 MB) + O(N).  N=2000 -> ~1.6e7 cheap ops
// after the input is consumed; input parsing (1.2e7 ints) dominates.
//
// ASCII only, C++14, scanf-based IO.

#include <cstdio>
#include <cstring>
#include <climits>

enum { MAXN = 2005 };
enum { INF = INT_MAX / 4 };

static unsigned char fw[MAXN * MAXN];   // fw[u*n+v] : cheapest u->v, 0 = none
static unsigned char bw[MAXN * MAXN];   // reversed graph, for dN[]
static int d1[MAXN], dN[MAXN], ord[MAXN];
static unsigned long long cnt[MAXN];
static char vis[MAXN];

// Dijkstra on a dense graph stored as a flat n*n byte matrix.
// dir = +1 : forward (row u -> column v)
// dir = -1 : backward (matrix is already the reversed graph)
static void dijkstra(const unsigned char *g, int n, int s, int *dist, int *order) {
    for (int i = 0; i < n; ++i) { dist[i] = INF; vis[i] = 0; }
    dist[s] = 0;
    int popped = 0;
    for (int it = 0; it < n; ++it) {
        int u = -1, best = INF;
        for (int i = 0; i < n; ++i)
            if (!vis[i] && dist[i] < best) { best = dist[i]; u = i; }
        if (u < 0) break;                      // everything left is unreachable
        vis[u] = 1;
        if (order) order[popped] = u;
        ++popped;
        const unsigned char *row = g + (long)u * n;
        for (int v = 0; v < n; ++v) {
            int c = row[v];
            if (!c) continue;
            int nd = dist[u] + c;              // c <= 10, dist <= 2000*10: no overflow
            if (nd < dist[v]) dist[v] = nd;
        }
    }
    if (order) order[popped] = -1;
}

int main(void) {
    int n, e;
    if (scanf("%d%d", &n, &e) != 2) return 0;
    if (n <= 0) return 0;

    // ---- step 1: read edges, merging parallel copies by MINIMUM cost ----
    for (int i = 0; i < e; ++i) {
        int a, b, c;
        if (scanf("%d%d%d", &a, &b, &c) != 3) break;
        --a; --b;
        unsigned char *cell = &fw[(long)a * n + b];
        if (*cell == 0 || (unsigned char)c < *cell) *cell = (unsigned char)c;
        unsigned char *rcell = &bw[(long)b * n + a];   // reversed edge
        if (*rcell == 0 || (unsigned char)c < *rcell) *rcell = (unsigned char)c;
    }

    // ---- step 2: d1 from town 1, dN from town N on the reversed graph ----
    dijkstra(fw, n, 0, d1, ord);
    if (d1[n - 1] >= INF) { printf("No answer\n"); return 0; }
    dijkstra(bw, n, n - 1, dN, 0);

    // ---- step 3: count shortest routes along the useful sub-DAG ----
    for (int i = 0; i < n; ++i) cnt[i] = 0;
    cnt[0] = 1;                                  // town 1 is useful (d1+dN==d1[N])
    for (int k = 0; k < n && ord[k] >= 0; ++k) {
        int u = ord[k];
        if (d1[u] + dN[u] != d1[n - 1]) continue;          // not on any shortest route
        if (!cnt[u]) continue;
        const unsigned char *row = fw + (long)u * n;
        for (int v = 0; v < n; ++v) {
            int c = row[v];
            if (!c) continue;
            if (d1[u] + c != d1[v]) continue;              // not an edge of the DAG
            if (d1[v] + dN[v] != d1[n - 1]) continue;      // v not useful (defensive)
            cnt[v] += cnt[u];
        }
    }

    printf("%d %llu\n", d1[n - 1], cnt[n - 1]);
    return 0;
}
