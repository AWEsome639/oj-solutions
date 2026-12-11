/* Hydro problem bzoj-P1016  [JSOI2008] Minimum Spanning Tree Count
 *
 * Task: given a simple undirected weighted graph (no self loops, no parallel
 * edges, at most 10 edges of any single weight), count the number of distinct
 * minimum spanning trees, modulo 31011.
 *
 * ---------------------------------------------------------------------------
 * Fact 1: every MST has the same multiset of edge weights.
 *   Run Kruskal; when a weight class w is reached, the number of edges of
 *   weight w that a minimum tree must take is fixed: it is rank(current
 *   contraction) minus rank(after adding all weight-w edges).  This is the
 *   graphic-matroid greedy invariant, so the answer factorises over weights.
 *
 * Fact 2: after contracting all components built from weights < w, an MST
 *   restricted to weight w is exactly a maximal spanning forest of the graph
 *   whose vertices are the current components and whose edges are the
 *   weight-w edges joining two different components.  Different forests give
 *   different trees, and every such forest extends to an MST.
 *
 * Consequence: answer = product over weight classes of
 *   (number of maximal spanning forests of that class's contracted graph).
 *
 * Why "forest with need edges" is exactly "maximal forest":
 *   let B = number of components before the class, A = number after adding
 *   all usable class edges.  A forest on B contracted vertices has full rank
 *   B-A only if it spans every connected piece, i.e. it is a spanning forest
 *   of each piece; conversely each spanning forest has exactly B-A edges.
 *   So counting acyclic subsets of size need = B-A is the same thing.
 *
 * Enumeration: the statement caps a weight class at 10 edges, so all 2^k
 * subsets (k <= 10, at most 1024 leaves) are tried; cycles are detected with
 * a DSU copy.  Complexity O(m log m + sum over classes 2^k * n) with
 * k <= 10, i.e. a few million operations at n = 100, m = 1000.
 *
 * Note on recursion: the only recursion here is the subset enumeration, with
 * depth at most 10.  Graph traversal is not used at all, so no iterative DFS
 * is needed for large graphs (the DSU find is iterative).
 */
#include <cstdio>
#include <algorithm>
using namespace std;

const int MOD = 31011;
const int MAXN = 105;
const int MAXM = 1005;

struct Edge { int u, v, w; } e[MAXM];

int n, m;
int par[MAXN];

/* iterative find with path halving (no recursion on large structures) */
int findr(int *p, int x) {
    while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; }
    return x;
}

int cu[MAXM], cv[MAXM];   /* usable edges of the current weight class */
int gk;                   /* how many of them */
int need;                 /* how many of them a minimum tree must take */
long long ways;           /* number of maximal forests of this class */

/* Enumerate subsets of the class edges.  par is read-only for the caller. */
void dfs(int idx, int chosen, int *base) {
    if (chosen == need) { ways++; return; }          /* skip the rest */
    if (idx == gk || gk - idx < need - chosen) return;
    dfs(idx + 1, chosen, base);                      /* leave this edge out */
    int np[MAXN];
    for (int i = 1; i <= n; i++) np[i] = base[i];
    int a = findr(np, cu[idx]), b = findr(np, cv[idx]);
    if (a != b) {                                    /* keep it: still acyclic */
        np[a] = b;
        dfs(idx + 1, chosen + 1, np);
    }
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; i++) scanf("%d %d %d", &e[i].u, &e[i].v, &e[i].w);
    sort(e, e + m, [](const Edge &a, const Edge &b) { return a.w < b.w; });

    for (int i = 1; i <= n; i++) par[i] = i;

    long long ans = 1;
    for (int i = 0; i < m; ) {
        int j = i;
        while (j < m && e[j].w == e[i].w) j++;

        /* usable edges of this class: they join two current components */
        gk = 0;
        int tmp[MAXN];
        for (int v = 1; v <= n; v++) tmp[v] = par[v];
        for (int t = i; t < j; t++)
            if (findr(tmp, e[t].u) != findr(tmp, e[t].v)) {
                cu[gk] = e[t].u; cv[gk] = e[t].v; gk++;
            }

        /* B - A : rank contributed by this class */
        int B = 0, A = 0;
        for (int v = 1; v <= n; v++) tmp[v] = par[v];
        for (int v = 1; v <= n; v++) if (findr(tmp, v) == v) B++;
        for (int t = 0; t < gk; t++) {
            int a = findr(tmp, cu[t]), b = findr(tmp, cv[t]);
            if (a != b) tmp[a] = b;
        }
        for (int v = 1; v <= n; v++) if (findr(tmp, v) == v) A++;
        need = B - A;

        ways = 0;
        if (need == 0) ways = 1;
        else dfs(0, 0, par);
        ans = ans * (ways % MOD) % MOD;

        /* contract every usable edge: any maximal forest yields this partition */
        for (int t = 0; t < gk; t++) {
            int a = findr(par, cu[t]), b = findr(par, cv[t]);
            if (a != b) par[a] = b;
        }
        i = j;
    }

    int comps = 0;
    for (int v = 1; v <= n; v++) if (findr(par, v) == v) comps++;
    if (comps > 1) ans = 0;      /* no spanning tree at all */
    printf("%lld\n", ans);
    return 0;
}
