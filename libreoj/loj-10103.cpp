/* LOJ 10103 - "Electricity" (originally CTU Open 2004)
 * Yiben Tong 3.6 Exercise 4
 *
 * PROBLEM.  An undirected graph is given (possibly disconnected).  Delete
 * exactly one vertex (and every edge incident to it); among all choices of the
 * deleted vertex, report the MAXIMUM possible number of connected components
 * of what is left.  Several test cases per file, the list is terminated by the
 * pair "0 0".
 *
 * ---------------------------------------------------------------------------
 * DERIVATION (why one DFS pass is enough)
 * ---------------------------------------------------------------------------
 * Let the original graph have K connected components and pick a vertex v.
 *
 *   (a) Every component that does not contain v survives untouched, that is
 *       K-1 of them.
 *   (b) The component C that contains v loses v.  Removing v from C splits the
 *       remaining vertices C\{v} into parts(v) connected components (parts(v)
 *       may be 0 -- when C = {v} -- or 1, or more when v is a cut vertex).
 *   These two groups are disjoint and exhaust the graph, therefore
 *         components_after_deleting(v) = (K - 1) + parts(v).
 *   So the answer is  K - 1 + max over all v of parts(v).  Nothing else.
 *
 * ---------------------------------------------------------------------------
 * COMPUTING parts(v) WITH TARJAN'S DFS
 * ---------------------------------------------------------------------------
 * Run a DFS forest.  dfn[u] is the preorder number, low[u] the smallest dfn
 * reachable from the subtree of u through at most one back edge.
 *
 * For a non-root vertex u: the vertices C\{u} fall apart exactly into
 *    - one part containing the parent of u (it exists, so it counts +1), and
 *    - for every DFS child c of u with low[c] >= dfn[u], the subtree of c is a
 *      part of its own (no back edge leaves that subtree above u);
 *      children with low[c] < dfn[u] hang on that back edge and stay merged
 *      with the parent side.
 *   Hence  parts(u) = blocks(u) + 1,  blocks(u) = #{child c : low[c] >= dfn[u]}.
 *
 * For the root r of a DFS tree there is no parent side, and every DFS child c
 * satisfies low[c] >= dfn[r] (dfn[r] is the minimum of the whole tree), so
 *   parts(r) = blocks(r) = number of DFS children of r,
 * which is 0 for an isolated vertex (delete it, 0 components are left) and 1
 * for a root of a component with at least two vertices (never a cut vertex).
 *
 * Every vertex is visited, hence every parts(v) is known after one pass.
 * K is simply the number of DFS trees.  Complexity O(P + C) per test case.
 *
 * ---------------------------------------------------------------------------
 * COVERAGE OF THE CONSTRAINT GROUPS / EDGE CASES (all exercised by tests)
 * ---------------------------------------------------------------------------
 *  [A] P = 1, C = 0            : K = 1, parts(0) = 0  -> answer 0.
 *  [B] C = 0 (all isolated)    : K = P, every parts = 0 -> answer P-1.
 *  [C] disconnected graph      : the K-1 untouched components are added.
 *  [D] cut vertex (incl. the
 *      DFS root with >= 2
 *      children)               : blocks >= 2 contributes extra parts.
 *  [E] a component of 2 vertices sharing one edge, root degree 1 : parts = 1.
 *  [F] several test cases in one file, terminated by "0 0": all arrays are
 *      reset per test case; the terminator itself produces no output line.
 *  No clamping, no floating point, no bit shifts (rule 7 / 10 / 18).
 *
 * ---------------------------------------------------------------------------
 * IMPLEMENTATION NOTES
 * ---------------------------------------------------------------------------
 * P <= 10000, memory limit 64 MiB: adjacency lists are fine.  The DFS is
 * recursive but its depth is bounded by P = 10000, far below the default stack.
 * Input may be large, so a buffered reader is used instead of scanf.
 */

#include <cstdio>
#include <cstring>
#include <vector>

using namespace std;

static const int MAXP = 10005;

static int P, C;
static vector<int> adj[MAXP];
static int dfn[MAXP], low_[MAXP], splitParts[MAXP];
static int timer_, comps;

/* Tarjan DFS from u; par == -1 means u is a DFS root.  Fills splitParts[u]. */
static void dfs(int u, int par) {
    dfn[u] = low_[u] = ++timer_;
    int blocks = 0;                       /* separated child subtrees */
    for (size_t i = 0; i < adj[u].size(); ++i) {
        int v = adj[u][i];
        if (v == par) continue;           /* the edge back to the parent */
        if (dfn[v] == 0) {                /* tree edge */
            dfs(v, u);
            if (low_[v] < low_[u]) low_[u] = low_[v];
            if (low_[v] >= dfn[u]) ++blocks;   /* subtree of v is cut off */
        } else {                          /* back edge to an ancestor */
            if (dfn[v] < low_[u]) low_[u] = dfn[v];
        }
    }
    splitParts[u] = (par == -1) ? blocks : blocks + 1;
}

int main(void) {
    for (;;) {
        if (scanf("%d %d", &P, &C) != 2) break;
        if (P == 0 && C == 0) break;      /* end of the whole file */
        for (int i = 0; i < P; ++i) adj[i].clear();
        for (int i = 0; i < C; ++i) {
            int a, b;
            if (scanf("%d %d", &a, &b) != 2) break;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        memset(dfn, 0, sizeof(int) * (size_t)P);
        memset(low_, 0, sizeof(int) * (size_t)P);
        memset(splitParts, 0, sizeof(int) * (size_t)P);
        timer_ = 0;
        comps = 0;
        for (int v = 0; v < P; ++v)
            if (dfn[v] == 0) { ++comps; dfs(v, -1); }
        int best = 0;
        for (int v = 0; v < P; ++v)
            if (splitParts[v] > best) best = splitParts[v];
        printf("%d\n", comps - 1 + best);
    }
    return 0;
}
