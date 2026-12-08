// LOJ #2559  "HNOI2003" Fire Station
//
// Problem: a tree with n vertices. Place the minimum number of stations on
// vertices so that every vertex is at distance <= 2 from some station.
//
// Algorithm (greedy from the deepest vertex upwards):
//   1. Root the tree at 1. This is free: the input gives a_i < i for every
//      i > 1, so parent[i] = a_i already builds the rooted tree, and
//      depth[i] = depth[a_i] + 1 can be filled in increasing vertex order.
//   2. Process vertices by non-increasing depth.
//   3. If v is still uncovered, put a station at the highest ancestor of v
//      within distance 2, i.e. at v's grandfather (or at the root when v has
//      fewer than two ancestors), then mark every vertex within distance 2
//      of that station as covered.
//
// Correctness (exchange argument).
// Invariant before handling v: all vertices deeper than v are covered by the
// stations P placed so far, and there is an optimal solution S with P subset S.
// If v is uncovered, no station in P covers v, so S contains a station x
// outside P with dist(x,v) <= 2. Let g be the grandfather of v (the root when
// depth(v) < 2) and S' = (S - {x}) + {g}. Claim: S' is still feasible.
//   * Any vertex that x covered and that is deeper than v is covered by P,
//     and P stays in S'.
//   * Let y be a vertex covered by x with depth(y) <= depth(v).
//     If depth(x) > depth(v), then dist(x,v) <= 2 forces x to be v or a
//     child/grandchild of v; the only such y with depth(y) <= depth(v) are
//     v itself (and parent(v) when x is a child of v), both within distance
//     2 of g.
//     If depth(x) <= depth(v), then dist(x,v) <= 2 forces x to be one of
//     v, parent(v), a sibling of v, or g. For every such x, each y with
//     dist(x,y) <= 2 and depth(y) <= depth(v) is one of v, parent(v), a
//     sibling of v, g, parent(g), or a sibling of parent(v); all of them
//     are within distance 2 of g.
//   Hence S' is feasible, |S'| = |S| and P + {g} is a subset of S'.
//   Induction gives |P_final| = OPT.
//
// Complexity: O(n log n) time (the depth sort dominates). Building the tree
// and marking is O(n) per station in the worst case, O(n^2) in total, which
// is at most about 10^6 operations for n <= 1000. Memory: O(n).
//
// Endpoint check for a path: the answer is ceil(n/5) (one station covers a
// window of 5 consecutive vertices, and windows can be laid consecutively).

#include <cstdio>
#include <vector>
#include <algorithm>

static const int MAXN = 1005;

int n;
std::vector<int> adj[MAXN];
int par[MAXN];       // par[1] = 0, par[i] = a_i for i >= 2
int dep[MAXN];
bool covered[MAXN];
int order[MAXN];

// Mark s and every vertex at distance <= 2 from s as covered.
static void cover(int s) {
    covered[s] = true;
    for (size_t i = 0; i < adj[s].size(); ++i) {
        int x = adj[s][i];
        covered[x] = true;
        for (size_t j = 0; j < adj[x].size(); ++j) {
            covered[adj[x][j]] = true;
        }
    }
}

int main() {
    if (scanf("%d", &n) != 1) return 0;

    par[1] = 0;
    dep[1] = 0;
    for (int i = 2; i <= n; ++i) {
        int a;
        if (scanf("%d", &a) != 1) return 0;
        par[i] = a;
        dep[i] = dep[a] + 1;      // a < i, so dep[a] is already known
        adj[i].push_back(a);
        adj[a].push_back(i);
    }

    for (int i = 1; i <= n; ++i) order[i - 1] = i;
    std::sort(order, order + n, [](int x, int y) {
        if (dep[x] != dep[y]) return dep[x] > dep[y];
        return x < y;             // deterministic tie break; ties are irrelevant
    });

    int ans = 0;
    for (int k = 0; k < n; ++k) {
        int v = order[k];
        if (covered[v]) continue;
        int s = v;                // highest ancestor within distance 2
        if (par[s] != 0) s = par[s];
        if (par[s] != 0) s = par[s];
        cover(s);
        ++ans;
    }

    printf("%d\n", ans);
    return 0;
}
