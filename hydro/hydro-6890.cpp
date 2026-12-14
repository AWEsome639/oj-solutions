// Hydro pid 6890 -- luogu#P2860 [USACO06JAN] Redundant Paths G
//
// Task: the F pastures form a connected undirected multigraph (R roads, there
// may be several roads between the same pair).  Add the minimum number of new
// roads so that every pair of pastures has at least two routes that do not
// share a road.
//
// Derivation
// ----------
// 1) "Two edge-disjoint routes between every pair" is the same as "the graph
//    has no bridge".  If an edge is a bridge, the two sides have only that
//    edge to cross, so they have no two edge-disjoint routes; conversely, if
//    no edge is a bridge then every edge lies on a cycle and the edge version
//    of Menger's theorem gives two edge-disjoint routes for every pair.
// 2) Delete every bridge.  Each remaining component is 2-edge-connected.  The
//    graph is connected, so contracting the components gives a graph with one
//    node per component and one edge per bridge, and that graph is a tree T
//    (a cycle of bridges would make each of its edges non-bridge).  T is the
//    "bridge tree".
// 3) One new road (a,b) closes exactly one cycle in T: the T-path between the
//    contracted nodes of a and b.  Every edge of T must be covered by some
//    such cycle, otherwise the bridge survives.  So the question becomes:
//    cover all edges of a tree by the minimum number of paths.
//    * Lower bound: each leaf edge must be covered; a path has two ends, so
//      k paths can touch at most 2k leaf edges; hence k >= ceil(L/2) for L
//      leaves (L >= 2; a single node needs 0 paths).
//    * Upper bound: sort the leaves and join leaf i with leaf i+floor(L/2)
//      (cyclic); the resulting paths cover the whole tree.  Hence the answer
//      is exactly ceil(L/2).
// 4) The bridge tree has a single node iff the input already has no bridge,
//    and then the answer is 0 (the formula ceil(0/2)=0 also gives 0, so a
//    single code path handles it).
//
// Implementation notes
// --------------------
// * Tarjan's bridge algorithm is written iteratively: F is up to 5000 and the
//   DFS tree can be one long chain, so recursion could overflow the stack.
// * Roads are stored with edge ids; the parent edge is skipped by id, not by
//   the parent vertex, because two roads may join the same pair (a pair of
//   parallel roads is a cycle and none of them is a bridge).
// * Complexity: O(F + R) time, O(F + R) memory.
//
// ASCII only, C++14, scanf/printf I/O.

#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

// Returns the minimum number of roads to add.  F = number of pastures,
// R = number of roads, (eu[i], ev[i]) is the i-th road (1-based vertices).
static int solve_core(int F, int R, const vector<int>& eu, const vector<int>& ev) {
    // adjacency lists of (neighbour, edge id)
    vector<vector<pair<int, int> > > adj(F + 1);
    for (int i = 0; i < R; ++i) {
        adj[eu[i]].push_back(make_pair(ev[i], i));
        adj[ev[i]].push_back(make_pair(eu[i], i));
    }

    // ---- iterative Tarjan: dfn/low, dfn == 0 means "not visited" ----
    vector<int> dfn(F + 1, 0), low(F + 1, 0), parentEdge(F + 1, -1), it(F + 1, 0);
    vector<char> isBridge(R, 0);
    vector<int> stk;
    int timer = 0;
    for (int s = 1; s <= F; ++s) {
        if (dfn[s] != 0) continue;
        dfn[s] = low[s] = ++timer;
        stk.push_back(s);
        while (!stk.empty()) {
            int u = stk.back();
            if (it[u] < (int)adj[u].size()) {
                int v = adj[u][it[u]].first;
                int id = adj[u][it[u]].second;
                ++it[u];
                if (id == parentEdge[u]) continue;   // same road, not a back edge
                if (dfn[v] == 0) {                   // tree edge
                    parentEdge[v] = id;
                    dfn[v] = low[v] = ++timer;
                    stk.push_back(v);
                } else if (dfn[v] < low[u]) {        // back edge to an ancestor
                    low[u] = dfn[v];
                }
            } else {                                  // u is finished
                stk.pop_back();
                if (!stk.empty()) {
                    int p = stk.back();               // DFS parent of u
                    if (low[u] < low[p]) low[p] = low[u];
                    if (low[u] > dfn[p]) isBridge[parentEdge[u]] = 1;
                }
            }
        }
    }

    // ---- contract 2-edge-connected components (walk only non-bridge roads) ---
    vector<int> comp(F + 1, -1);
    int cc = 0;
    for (int s = 1; s <= F; ++s) {
        if (comp[s] != -1) continue;
        comp[s] = cc;
        stk.clear();
        stk.push_back(s);
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            for (size_t j = 0; j < adj[u].size(); ++j) {
                int v = adj[u][j].first;
                int id = adj[u][j].second;
                if (isBridge[id] || comp[v] != -1) continue;
                comp[v] = cc;
                stk.push_back(v);
            }
        }
        ++cc;
    }

    // ---- degree of every node of the bridge tree, count its leaves ----
    vector<int> deg(cc, 0);
    for (int i = 0; i < R; ++i) {
        if (!isBridge[i]) continue;
        ++deg[comp[eu[i]]];
        ++deg[comp[ev[i]]];
    }
    int leaves = 0;
    for (int i = 0; i < cc; ++i) {
        if (deg[i] == 1) ++leaves;
    }

    // one contracted node means "already bridgeless" -> 0
    return (leaves + 1) / 2;
}

int main() {
    int F, R;
    if (scanf("%d %d", &F, &R) != 2) return 0;
    vector<int> eu(R), ev(R);
    for (int i = 0; i < R; ++i) {
        if (scanf("%d %d", &eu[i], &ev[i]) != 2) return 0;
    }
    printf("%d\n", solve_core(F, R, eu, ev));
    return 0;
}
