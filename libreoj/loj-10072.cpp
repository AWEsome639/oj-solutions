/*
 * LOJ 10072 - Sightseeing Trip (CEOI 1999)
 * Minimum-weight simple cycle with at least 3 vertices in an undirected
 * weighted graph.  Print the vertices of one optimal cycle in cyclic
 * order, or the exact text "No solution." when no cycle exists.
 *
 * Model
 * -----
 * Parallel edges between the same pair of vertices: only the lightest one
 * can matter, because a simple cycle uses at most one edge between two
 * given vertices.  Self-loops (x == y) can never belong to a cycle with
 * three distinct vertices, so they are ignored.
 *
 * Algorithm: Floyd-style minimum cycle enumeration.
 * Time O(n^3), memory O(n^2).
 *
 * Invariant
 * ---------
 * Before iteration k, d[i][j] is the shortest i-j path whose internal
 * vertices all lie in {1, ..., k-1}.
 *
 * Candidate
 * ---------
 * For i < j < k, if d[i][j], w[i][k] and w[k][j] are all finite, then
 *     d[i][j] + w[i][k] + w[k][j]
 * is the weight of the simple cycle  i -> ... -> j -> k -> i.
 * Simplicity: all edge weights are positive, so a shortest path never
 * repeats a vertex; the d-path avoids k because its internal vertices are
 * < k, and i, j, k are pairwise distinct.
 *
 * Completeness (why no optimal cycle is missed)
 * ---------------------------------------------
 * Take an optimal cycle C and let k be its largest vertex.  Let i and j be
 * the two neighbours of k on C.  Removing k from C leaves a simple i-j
 * path whose internal vertices are all smaller than k, so its weight is at
 * least d[i][j] at the moment iteration k starts (the invariant gives the
 * true shortest such path).  Therefore
 *     candidate(i, j, k) <= weight(C) = OPT.
 * Every candidate is itself a real cycle, so no candidate is smaller than
 * OPT either; hence the minimum over all candidates equals OPT.
 *
 * Reconstruction
 * --------------
 * The stored triple (bi, bj, bk) satisfies: there is an optimal cycle whose
 * largest vertex is bk and whose other two special vertices are bi < bj < bk.
 * The cycle is a shortest bi-bj path inside the vertex set {1,...,bk-1},
 * plus edges bj-bk and bk-bi.
 *
 * NOTE: we must NOT reconstruct through the final Floyd "next" pointers.
 * Later iterations (k' > bk) may legally shorten d[bi][bj] by routing
 * through bk itself (e.g. bi -> bk -> bj), which would make the printed
 * sequence repeat bk and no longer describe the recorded cycle.  Instead we
 * run one dense Dijkstra from bi on the subgraph induced by {1,...,bk-1},
 * which reproduces exactly the path the invariant promised at time bk.
 * This costs O(n^2) once, after the O(n^3) main loop.
 *
 * Edge cases
 * ----------
 * n < 3 or a graph with no cycle: best stays INF -> "No solution.".
 * Duplicate edges: keep the minimum, see Model above.
 */

#include <cstdio>
#include <vector>
#include <algorithm>

typedef long long ll;

static const ll INF = (ll)1e18;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    /* w[u][v] = weight of the lightest direct edge u-v (INF if none). */
    std::vector<std::vector<ll> > w(n + 1, std::vector<ll>(n + 1, INF));
    for (int i = 1; i <= n; ++i) w[i][i] = 0;

    for (int e = 0; e < m; ++e) {
        int x, y;
        ll z;
        if (scanf("%d %d %lld", &x, &y, &z) != 3) return 0;
        if (x == y) continue;                 /* self-loop is useless */
        if (z < w[x][y]) {                    /* parallel edges: keep min */
            w[x][y] = z;
            w[y][x] = z;
        }
    }

    std::vector<std::vector<ll> > d = w;      /* shortest path weights */
    ll best = INF;
    int bi = -1, bj = -1, bk = -1;

    for (int k = 1; k <= n; ++k) {
        /* Enumerate cycles whose largest vertex is exactly k.  d only uses
         * vertices < k here, so the candidate is a genuine simple cycle. */
        for (int i = 1; i < k; ++i) {
            for (int j = i + 1; j < k; ++j) {
                if (d[i][j] >= INF || w[i][k] >= INF || w[k][j] >= INF) continue;
                ll cand = d[i][j] + w[i][k] + w[k][j];
                if (cand < best) {
                    best = cand;
                    bi = i;
                    bj = j;
                    bk = k;
                }
            }
        }
        /* Relax shortest paths with k as an allowed internal vertex. */
        for (int i = 1; i <= n; ++i) {
            if (d[i][k] >= INF) continue;
            for (int j = 1; j <= n; ++j) {
                if (d[k][j] >= INF) continue;
                ll nd = d[i][k] + d[k][j];
                if (nd < d[i][j]) d[i][j] = nd;
            }
        }
    }

    if (best >= INF) {
        printf("No solution.\n");
        return 0;
    }

    /* Dense Dijkstra from bi on vertices {1,...,bk-1} (bk excluded). */
    std::vector<ll> dist(n + 1, INF);
    std::vector<int> par(n + 1, -1);
    std::vector<char> done(n + 1, 0);
    dist[bi] = 0;
    for (int it = 0; it < n; ++it) {
        int u = -1;
        for (int v = 1; v <= n; ++v) {
            if (done[v] || v >= bk || dist[v] >= INF) continue;
            if (u == -1 || dist[v] < dist[u]) u = v;
        }
        if (u == -1) break;
        done[u] = 1;
        for (int v = 1; v <= n; ++v) {
            if (done[v] || v >= bk || v == u || w[u][v] >= INF) continue;
            ll nd = dist[u] + w[u][v];
            if (nd < dist[v]) {
                dist[v] = nd;
                par[v] = u;
            }
        }
    }

    if (dist[bj] >= INF) {                    /* cannot happen; safety net */
        printf("No solution.\n");
        return 0;
    }

    /* Rebuild  bi -> ... -> bj, then append bk. */
    std::vector<int> cyc;
    for (int v = bj; v != -1; v = par[v]) {
        cyc.push_back(v);
        if (v == bi) break;
    }
    std::reverse(cyc.begin(), cyc.end());
    cyc.push_back(bk);

    /* Cosmetic: rotate so that the printed sequence starts at the minimum
     * vertex of the cycle (the cyclic order and the weight do not change). */
    int p = 0;
    for (int t = 1; t < (int)cyc.size(); ++t)
        if (cyc[t] < cyc[p]) p = t;

    for (int t = 0; t < (int)cyc.size(); ++t) {
        if (t) printf(" ");
        printf("%d", cyc[(p + t) % (int)cyc.size()]);
    }
    printf("\n");
    return 0;
}
