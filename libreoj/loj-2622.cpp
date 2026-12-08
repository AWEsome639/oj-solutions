// LOJ 2622 "JSOI2008" Minimum-Spanning-Tree Counting.
// displayId = API id = 2622 (getProblem meta.id == meta.displayId == 2622).
//
// ---------------------------------------------------------------------------
// Statement (short form)
//   A simple undirected weighted graph, n <= 100 nodes, m <= 1000 edges,
//   edge weights 1 <= c <= 1e9, no self loops, no parallel edges, and
//   "at most 10 edges share the same weight".  Count the number of distinct
//   minimum spanning trees and print it modulo 31011.  Two MSTs differ iff
//   their edge sets differ.  If the graph is disconnected there is no
//   spanning tree at all and the answer is 0.
//   Time 1000 ms, memory 125 MiB, checker = integers, standard IO
//   (judgeInfo has no fileIo field, so no freopen).
//
// ---------------------------------------------------------------------------
// Model
//
//   Let G_w be the set of edges of weight exactly w and let G_{<w} be the set
//   of edges of weight < w.  Sort the distinct weights w_1 < w_2 < ... < w_t.
//   Run Kruskal group by group; before group g the DSU holds the partition
//   P_{g-1} produced by the edges of weight < w_g.  Contract every DSU class
//   of P_{g-1} to a single node:  the edges of G_{w_g} then form a multigraph
//   H_g on those nodes, and an edge whose endpoints are already in the same
//   class becomes a self loop.
//
//   Theorem (Kruskal invariance for equal weights).
//     (a) The number k_g of edges of weight w_g in ANY minimum spanning tree
//         equals the number of edges Kruskal accepts out of G_{w_g}; k_g is
//         the graphic-matroid rank of H_g on the contracted node set, i.e.
//         (#nodes of H_g) - (#connected components of H_g).
//     (b) Within G_{w_g} the MST uses an arbitrary MAXIMAL acyclic subset of
//         H_g, and every maximal acyclic subset of H_g has exactly k_g edges.
//     (c) The partition P_g after weight w_g is therefore the same for every
//         MST: it is the partition obtained by adding all of G_{w_g}.
//
//   Proof sketch (exchange argument, the standard matroid fact).
//     The acyclic subsets of edges form a matroid (the graphic matroid).  For
//     a fixed weight class, greedy on the class only sees the contracted
//     matroid of H_g; every maximal independent subset of H_g is a basis of
//     the span of G_{w_g}, every basis has the same size = rank(H_g), and the
//     span (= the connectivity that all of H_g induces) does not depend on
//     the chosen basis.  Hence (a), (b), (c).  Nothing here assumes that the
//     weights are distinct or that the graph is connected.
//
//   Corollary (factorisation).
//     An MST is determined by choosing, independently for every weight class
//     w_g, a maximal acyclic subset of H_g.  Choices for different classes are
//     independent: after class g the partition is P_g whatever was chosen, so
//     H_{g+1} is the same for all choices.  Therefore
//              #MST  =  product over g of  #(maximal acyclic subsets of H_g)
//                    =  product over g of  #(k_g-element acyclic subsets of H_g).
//     The second form is what we code: any acyclic subset of H_g with
//     exactly k_g = rank(H_g) edges is automatically maximal (a larger
//     acyclic subset would contradict the rank), and conversely every maximal
//     acyclic subset has k_g edges.
//
// Algorithm
//   * Read the edges, sort by weight.
//   * For each maximal block of equal weight (the statement guarantees the
//     block has at most 10 edges, so 2^10 = 1024 subsets):
//       - copy the DSU, run greedy Kruskal inside the block to get k;
//       - enumerate all C(c,k) subsets of the block; a subset is counted iff
//         adding its edges one by one to a copy of the pre-block DSU never
//         hits an already-connected pair (i.e. the subset is acyclic in H_g);
//       - ans = ans * (count mod 31011) mod 31011;
//       - union the greedy (canonical) merges into the real DSU;
//   * If the real DSU merged fewer than n-1 times the graph is disconnected
//     and the answer is 0 (a spanning tree cannot exist).
//
//   We never divide, we only add 1 per valid subset and multiply counts, so
//   the composite modulus 31011 = 3 * 10337 is harmless (no inverse is ever
//   needed; rule 19 of the house rules).
//
// Correctness of the "acyclic" test
//   Contracting the DSU classes of P_{g-1} turns each block edge into an edge
//   or a self loop of H_g.  A subset S of block edges is acyclic in the usual
//   sense iff its edges, added one at a time, always join two different DSU
//   classes: a cycle in H_g is exactly a subset whose last edge closes a
//   path in the already-merged forest.  So the inner test decides exactly
//   "S is an acyclic subset of H_g".
//
// Edge cases
//   n = 1: the empty tree is the only spanning tree, answer 1 (mod 31011).
//   Disconnected graph: merged < n-1, answer 0 (MST does not exist).
//   k_g = 0: every edge of the block is a self loop in H_g, the only valid
//     subset is the empty one, count = 1, the product is unchanged.
//   A block whose edges are all accepted by Kruskal (k = c): only the whole
//     block is acyclic, count = 1.
//
// Overflow / bounds
//   All arithmetic is on long long; counts per block are at most C(10,5)=252
//   and ans < 31011, so ans * 252 < 7.9e6.  `int` masks are safe because
//   c <= 10 is guaranteed by the statement (1 << c <= 1024); no clamp and no
//   silent truncation is applied anywhere.
//
// Complexity
//   O(m log m) sorting plus, per weight block, O(2^c * n * alpha(n)) for the
//   enumeration; with c <= 10 and at most 100 full blocks this is at most
//   ~1.1e8 cheap DSU steps in the absolute worst case, and far less in
//   practice (the block sizes sum to m).  Memory O(n + m).
// ---------------------------------------------------------------------------
#include <cstdio>
#include <algorithm>

static const int MOD = 31011;
static const int MAXN = 105;
static const int MAXM = 1005;

struct Edge {
    int u;
    int v;
    long long w;
};

static Edge g_e[MAXM];

static bool cmpWeight(const Edge &a, const Edge &b) {
    return a.w < b.w;
}

struct DSU {
    int par[MAXN];
    int sz[MAXN];

    void init(int n) {
        for (int i = 0; i <= n; ++i) {
            par[i] = i;
            sz[i] = 1;
        }
    }
    int find(int x) {
        while (par[x] != x) {
            par[x] = par[par[x]];
            x = par[x];
        }
        return x;
    }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) {
            int t = a;
            a = b;
            b = t;
        }
        par[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; ++i) {
        if (scanf("%d %d %lld", &g_e[i].u, &g_e[i].v, &g_e[i].w) != 3) return 0;
    }
    std::sort(g_e, g_e + m, cmpWeight);

    if (n <= 1) {
        printf("1\n");
        return 0;
    }

    DSU dsu;
    dsu.init(n);
    long long ans = 1;
    int merged = 0;

    for (int i = 0; i < m; ) {
        int j = i;
        while (j < m && g_e[j].w == g_e[i].w) ++j;
        int c = j - i;              // block size, c <= 10 by the statement

        // k = rank of H_g = number of edges Kruskal takes from this block.
        DSU probe = dsu;
        int k = 0;
        for (int x = i; x < j; ++x) {
            if (probe.unite(g_e[x].u, g_e[x].v)) ++k;
        }

        // Count the k-element acyclic subsets of this block.
        long long ways = 0;
        int total = 1 << c;
        for (int mask = 0; mask < total; ++mask) {
            if (__builtin_popcount((unsigned int)mask) != k) continue;
            DSU t = dsu;
            bool ok = true;
            for (int b = 0; b < c; ++b) {
                if (((mask >> b) & 1) == 0) continue;
                if (!t.unite(g_e[i + b].u, g_e[i + b].v)) {
                    ok = false;
                    break;
                }
            }
            if (ok) ++ways;
        }
        ans = ans * (ways % MOD) % MOD;

        // Apply the canonical merges of this block to the real DSU.
        for (int x = i; x < j; ++x) {
            if (dsu.unite(g_e[x].u, g_e[x].v)) ++merged;
        }
        i = j;
    }

    if (merged != n - 1) {
        printf("0\n");
    } else {
        printf("%lld\n", ans % MOD);
    }
    return 0;
}
