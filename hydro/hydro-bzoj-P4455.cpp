// BZOJ P4455 / ZJOI2016 "Little Stars"
// ---------------------------------------------------------------
// Given a graph G on n vertices (m edges) and a tree T on n vertices,
// count bijections f: V(T) -> V(G) such that every tree edge (u,v) maps
// to an edge of G.  n <= 17.
//
// Idea: inclusion-exclusion over the set S of graph vertices that are
// allowed to be used:
//     answer = sum_{S subset of V(G)} (-1)^(n-|S|) * hom(T, G[S])
// where hom(T, G[S]) counts ALL (not necessarily injective) mappings of T
// into the subgraph induced by S.  A mapping whose image has size k is
// counted sum_{j=k..n} C(n-k, j-k) (-1)^(n-j) times, which is 0 unless
// k == n, hence only bijections survive.
//
// hom(T, G[S]) is a plain tree DP in reverse BFS order:
//     f[u][v] = product over children c of ( sum over w in S, (v,w) in E  f[c][w] )
//     hom(T, G[S]) = sum over v in S of f[root][v]
//
// Complexity: O( 2^n * (n + 2m) ) time, O(n^2) memory.
// All DP values are kept in __int128: for n = 17 a single hom(T, G[S])
// can reach n*(n-1)^(n-1) = 3.1e20, which does not fit in 64 bits,
// while the final answer is at most 17! = 3.6e14.
//
// No recursion is used anywhere (deep trees are handled iteratively),
// and input is read with scanf only.
#include <bits/stdc++.h>
using namespace std;

static int n, m;
static unsigned int adjm[17];      // adjacency bitmask of the graph
static vector<int> ch[17];         // children lists of the rooted tree
static int par[17], ord[17];
static __int128 f[17][17];

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        --u; --v;
        adjm[u] |= 1u << v;
        adjm[v] |= 1u << u;
    }
    vector<vector<int> > g(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        --u; --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    // Iterative BFS from vertex 0: parent, children, and a BFS order whose
    // reverse is a valid bottom-up order.
    int cnt = 0, qh = 0, qt = 0;
    static int q[17];
    for (int i = 0; i < n; i++) par[i] = -2;
    par[0] = -1;
    q[qt++] = 0;
    while (qh < qt) {
        int u = q[qh++];
        ord[cnt++] = u;
        for (size_t i = 0; i < g[u].size(); i++) {
            int w = g[u][i];
            if (w == par[u]) continue;
            par[w] = u;
            ch[u].push_back(w);
            q[qt++] = w;
        }
    }

    __int128 ans = 0;
    unsigned int full = (1u << n) - 1u;
    for (unsigned int mask = 1; mask <= full; mask++) {
        int pc = __builtin_popcount(mask);
        for (int i = cnt - 1; i >= 0; i--) {
            int u = ord[i];
            if (ch[u].empty()) {
                for (int v = 0; v < n; v++)
                    f[u][v] = ((mask >> v) & 1u) ? 1 : 0;
            } else {
                for (int v = 0; v < n; v++) {
                    if (!((mask >> v) & 1u)) { f[u][v] = 0; continue; }
                    __int128 prod = 1;
                    unsigned int nb = adjm[v] & mask;
                    for (size_t k = 0; k < ch[u].size(); k++) {
                        int c = ch[u][k];
                        __int128 s = 0;
                        unsigned int t = nb;
                        while (t) {
                            int w = __builtin_ctz(t);
                            t &= t - 1u;
                            s += f[c][w];
                        }
                        prod *= s;
                        if (prod == 0) break;
                    }
                    f[u][v] = prod;
                }
            }
        }
        __int128 h = 0;
        unsigned int t = mask;
        int root = ord[0];
        while (t) {
            int v = __builtin_ctz(t);
            t &= t - 1u;
            h += f[root][v];
        }
        if ((n - pc) & 1) ans -= h; else ans += h;
    }

    if (ans == 0) { puts("0"); return 0; }
    char buf[64];
    int k = 0;
    while (ans > 0) { buf[k++] = (char)('0' + (int)(ans % 10)); ans /= 10; }
    while (k > 0) putchar(buf[--k]);
    putchar('\n');
    return 0;
}
