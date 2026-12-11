// bzoj-P1907  Tree Path Cover (Play with Tree) - Hydro title: shu de lu jing fu gai
// Minimum number of vertex-disjoint simple paths that cover every vertex
// of a tree.
//
// A choice of edges with every vertex degree <= 2 forms a disjoint union of
// paths, because a tree has no cycle: each component is a path (a lone
// vertex counts as a path with 0 edges).  So a path cover with k paths uses
// exactly n-k edges, and the task becomes: pick as many edges as possible
// subject to degree <= 2 at every vertex.
//
// Tree DP, two states per vertex (rooted at 1):
//   h[u] = best edge count in subtree(u) when edge (u,parent) is NOT taken,
//          so u may connect to at most 2 children;
//   g[u] = best edge count when edge (u,parent) IS taken,
//          so u may connect to at most 1 child.
// For a child c, linking u-c gains g[c]+1-h[c], which is always 0 or 1, so
// we simply count the children that gain 1 and cap the count at 2 / 1.
//
// O(n) per test case, O(n) memory.

#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        if (n <= 1) {
            printf("%d\n", n);
            continue;
        }
        int m = 2 * (n - 1);
        vector<int> head(n + 1, -1), nxt(m), to(m);
        int ec = 0;
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            scanf("%d%d", &u, &v);
            to[ec] = v; nxt[ec] = head[u]; head[u] = ec++;
            to[ec] = u; nxt[ec] = head[v]; head[v] = ec++;
        }
        // Iterative root-1 traversal: order is a BFS queue, par holds parents.
        vector<int> par(n + 1, 0), order;
        order.reserve(n);
        order.push_back(1);
        par[1] = -1;
        for (int i = 0; i < (int)order.size(); i++) {
            int u = order[i];
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (v == par[u]) continue;
                par[v] = u;
                order.push_back(v);
            }
        }
        vector<int> h(n + 1, 0), g(n + 1, 0);
        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            int sumh = 0, gain = 0;
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (v == par[u]) continue;
                sumh += h[v];
                if (g[v] + 1 - h[v] == 1) gain++;
            }
            h[u] = sumh + (gain < 2 ? gain : 2);
            g[u] = sumh + (gain < 1 ? gain : 1);
        }
        printf("%d\n", n - h[1]);
    }
    return 0;
}
