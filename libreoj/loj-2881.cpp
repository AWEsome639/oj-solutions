// LibreOJ #2881 "JOISC 2014 Day3" Voltage (displayId = 2881, API id = 2881)
//
// Problem restated.
//   An undirected graph with n vertices and m edges (multi-edges allowed, the
//   graph may be disconnected).  Colour every vertex high or low.  An edge
//   carries current iff its two endpoints have DIFFERENT colours.  Count the
//   edges e for which some colouring makes e the ONLY edge that carries no
//   current, i.e. e is monochromatic and all other m-1 edges are bichromatic.
//
// Equivalently: e is good iff G - e is bipartite AND, with its bipartition,
// the two endpoints of e fall into the SAME side (so that e alone is
// monochromatic).  Note the bipartition of G - e is unique up to flipping each
// connected component, and flipping a whole component is free, so the only
// real obstruction is a cycle of odd length in G - e.
//
// ---------------------------------------------------------------------------
// Theory.  Root a DFS forest of G.  In an undirected DFS every non-tree edge
// joins a vertex to one of its ancestors.  For a non-tree edge (u,v) with v an
// ancestor of u, its fundamental cycle is
//        (tree path v..u) + (u,v),
// and it is odd exactly when colour(u) == colour(v), colour being the depth
// parity in the DFS tree.  Let
//        totOdd  = number of non-tree edges with an odd fundamental cycle,
//        totEven = number of non-tree edges with an even fundamental cycle.
// In a DFS tree the fundamental cycles generate the whole cycle space, hence
// every cycle is an XOR of fundamental cycles; in particular
//        G - e is bipartite  <=>  every non-tree edge whose fundamental cycle
//                                 avoids e is even.
//
// (A) e is a non-tree edge.  Removing e leaves exactly totOdd - [e is odd]
//     odd fundamental cycles.  So G - e is bipartite iff totOdd <= 1 and e is
//     the odd one.  Moreover, when totOdd == 1 and e is that edge, the dfs
//     colouring makes every remaining edge bichromatic (tree edges by
//     construction, even non-tree edges because their endpoints differ in
//     depth parity) and makes e monochromatic (its endpoints have equal
//     depth parity).  So such an e is good, and it is the only good non-tree
//     edge:  contribution = 1 if totOdd == 1 else 0.
//     (If totOdd == 0 the graph is bipartite and every non-tree edge is
//     bichromatic in every valid colouring, so no non-tree edge is good.)
//
// (B) e is a tree edge.  Let cut(e) = (A,B) be the two sides of the dfs tree
//     after deleting e.  Every other edge crossing the cut is a non-tree edge
//     whose fundamental cycle runs through e; call those edges the covers of
//     e.  Removing e, the graph splits; the two sides may be coloured
//     independently, and flipping all of B is exactly what turns e from
//     bichromatic into monochromatic.
//       * Bipartiteness of G - e: every fundamental cycle avoiding e must be
//         even, i.e. every odd non-tree edge must cover e  <=>  coverOdd == totOdd.
//       * "e monochromatic, everything else bichromatic": after flipping B,
//         crossing edges swap between bichromatic/monochromatic, so every
//         crossing edge must have been an odd cycle edge
//         <=>  coverEven == 0.
//     Both conditions are necessary and sufficient, so e (a tree edge) is
//     good iff coverOdd(e) == totOdd && coverEven(e) == 0.
//
// coverOdd / coverEven are obtained for all tree edges at once with the usual
// "difference on the tree": for a non-tree edge (u,v), v an ancestor of u,
//   oddDiff[u] += 1, oddDiff[v] -= 1,  then subtree-sum upwards.
// The subtree sum at x counts exactly the non-tree edges whose fundamental
// path uses the tree edge (parent(x), x).
//
// Answer = #{tree edges with coverOdd == totOdd, coverEven == 0}
//          + (totOdd == 1 ? 1 : 0).
//
// Complexity: O(n + m) time (one DFS pass plus one reverse-order pass),
// O(n + m) memory.  No recursion, so a 1e5-deep chain cannot overflow the
// stack.
//
// Sanity checks against the statements of the samples:
//   sample 2:  n=4, m=4, edges 1-2, 2-3, 3-2, 4-3.  The only non-tree edge is
//   the second 2-3, an even fundamental cycle, so totOdd = 0 and it covers the
//   tree edge 2-3.  Tree edges 1-2 and 3-4 satisfy coverOdd == 0 == totOdd and
//   coverEven == 0  ->  answer 2, matching the expected output.

#include <cstdio>

const int MAXN = 100005;
const int MAXM = 200005;

int n, m;

int head[MAXN];
int adjTo[2 * MAXM];
int adjId[2 * MAXM];
int adjNext[2 * MAXM];
int adjCnt;

int color[MAXN];   // -1 = unseen, otherwise depth parity
int depth[MAXN];
int parent[MAXN];
int parentEdge[MAXN];
int itPos[MAXN];
int stk[MAXN];
int order[MAXN];
int ordCnt;

int oddDiff[MAXN];
int evenDiff[MAXN];
// Only the TOTAL number of odd fundamental cycles is needed: it is the number
// of cycles that have to be destroyed.  Even fundamental cycles never have to
// be destroyed, so their total is irrelevant -- what matters is, per tree edge,
// whether an even cycle covers it (that is evenDiff after the tree sums).
int totOdd;

void addArc(int u, int v, int id) {
    adjTo[adjCnt] = v;
    adjId[adjCnt] = id;
    adjNext[adjCnt] = head[u];
    head[u] = adjCnt++;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;

    for (int i = 1; i <= n; ++i) {
        head[i] = -1;
        color[i] = -1;
        depth[i] = 0;
        parent[i] = 0;
        parentEdge[i] = -1;
        itPos[i] = 0;
        oddDiff[i] = 0;
        evenDiff[i] = 0;
    }
    adjCnt = 0;
    ordCnt = 0;
    totOdd = 0;

    for (int i = 0; i < m; ++i) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) return 0;
        addArc(a, b, i);
        addArc(b, a, i);
    }

    // Iterative DFS over the whole graph (forest).
    for (int root = 1; root <= n; ++root) {
        if (color[root] != -1) continue;
        color[root] = 0;
        depth[root] = 0;
        parent[root] = 0;
        parentEdge[root] = -1;
        itPos[root] = head[root];
        int top = 0;
        stk[top++] = root;
        order[ordCnt++] = root;

        while (top > 0) {
            int u = stk[top - 1];
            int e = itPos[u];
            if (e == -1) {
                --top;
                continue;
            }
            itPos[u] = adjNext[e];
            int id = adjId[e];
            if (id == parentEdge[u]) continue;   // the edge we came in by
            int v = adjTo[e];
            if (color[v] == -1) {
                color[v] = color[u] ^ 1;
                depth[v] = depth[u] + 1;
                parent[v] = u;
                parentEdge[v] = id;
                itPos[v] = head[v];
                order[ordCnt++] = v;
                stk[top++] = v;
            } else if (depth[v] < depth[u]) {
                // Non-tree edge u -> ancestor v.  Count it exactly once: the
                // ancestor side has smaller depth, the descendant side larger.
                if (color[u] == color[v]) {
                    ++totOdd;
                    ++oddDiff[u];
                    --oddDiff[v];
                } else {
                    ++evenDiff[u];
                    --evenDiff[v];
                }
            }
        }
    }

    // Reverse discovery order: descendants before ancestors, so subtree sums
    // are complete when a vertex is handled.
    int answer = 0;
    for (int i = ordCnt - 1; i >= 0; --i) {
        int u = order[i];
        int p = parent[u];
        if (p == 0) continue;              // root of a dfs tree: no edge above
        if (oddDiff[u] == totOdd && evenDiff[u] == 0) ++answer;
        oddDiff[p] += oddDiff[u];
        evenDiff[p] += evenDiff[u];
    }

    if (totOdd == 1) ++answer;

    printf("%d\n", answer);
    return 0;
}
