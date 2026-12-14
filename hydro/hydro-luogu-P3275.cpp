// Hydro pid luogu-P3275  [SCOI2011] Tangguo (candies)
// n kids, k requirements, kid i gets x[i] >= 1 INTEGER candies.
//   X=1: x[a] == x[b]     X=2: x[a] <  x[b]
//   X=3: x[a] >= x[b]     X=4: x[a] >  x[b]
//   X=5: x[a] <= x[b]
// Print the minimum possible sum of x[i], or -1 if impossible.
//
// MODEL
// Every requirement is a lower bound of the form x[v] >= x[u] + w, w in {0,1}:
//   X=1 (a==b is harmless) -> edges a->b w=0 and b->a w=0 (both directions)
//   X=2  x[a] <  x[b]      -> x[b] >= x[a]+1 -> edge a->b w=1
//   X=3  x[a] >= x[b]      -> x[a] >= x[b]+0 -> edge b->a w=0
//   X=4  x[a] >  x[b]      -> x[a] >= x[b]+1 -> edge b->a w=1
//   X=5  x[a] <= x[b]      -> x[b] >= x[a]+0 -> edge a->b w=0
// plus the base x[i] >= 1 for every i (handled as dp base value 1).
//
// FEASIBILITY
// A system x[v] >= x[u]+w is feasible iff no cycle has positive total weight;
// then d[v] = max(1, max over incoming edges of d[u]+w) is the componentwise
// smallest solution (every feasible x dominates d, by induction on a shortest
// derivation path), so it also minimises the sum.
//
// All weights are 0 or 1, hence a cycle is positive iff it contains a w=1 edge.
// An edge u->v with w=1 lies on a cycle iff u,v are in the same SCC (the tree
// path v->u inside the SCC closes the cycle).  So:
//     answer is -1  <=>  exists edge u->v with w=1 and scc[u]==scc[v].
// Note this also covers X=2 / X=4 with a==b (a positive self loop).
//
// COMPUTATION
// Inside one SCC every cycle has weight 0, so all its nodes must take the same
// value; contract SCCs, get a DAG, and run a longest-path DP in topological
// order (Kahn).  dp starts at 1 because x[i] >= 1 everywhere.
// dp value <= number of SCCs <= n, so int is enough for dp, while the SUM can
// reach n*n = 1e10 and therefore needs long long.
//
// Iterative Tarjan (no recursion): n is 1e5, a chain this deep would overflow
// the C stack.  Array-based adjacency (CSR) keeps the constants small.
//
// Complexity O(n + k) time, O(n + k) memory.

#include <cstdio>
#include <cstring>

static const int MAXN = 100005;
static const int MAXM = 300005;   // <= 2 edges per requirement

static int head[MAXN], nxt[MAXM], to_[MAXM], wt[MAXM], ecnt;
static int dfn[MAXN], low[MAXN], comp[MAXN], stk[MAXN], instk[MAXN];
static int fr_v[MAXN], fr_e[MAXN];               // iterative DFS stack
static int chead[MAXN], cnxt[MAXM], cto[MAXM], cw[MAXM], ccnt;
static int cindeg[MAXN], dp[MAXN], q[MAXN];

static void addEdge(int u, int v, int w) {
    to_[ecnt] = v; wt[ecnt] = w; nxt[ecnt] = head[u]; head[u] = ecnt++;
}

int main() {
    int n, k;
    if (scanf("%d%d", &n, &k) != 2) return 0;
    memset(head, -1, sizeof(int) * (n + 1));
    ecnt = 0;
    for (int i = 0; i < k; i++) {
        int x, a, b;
        scanf("%d%d%d", &x, &a, &b);
        if (x == 1) {
            if (a == b) continue;               // a==b adds nothing
            addEdge(a, b, 0);
            addEdge(b, a, 0);
        } else if (x == 2) {
            addEdge(a, b, 1);                   // x[b] >= x[a] + 1
        } else if (x == 3) {
            addEdge(b, a, 0);                   // x[a] >= x[b]
        } else if (x == 4) {
            addEdge(b, a, 1);                   // x[a] >= x[b] + 1
        } else {
            addEdge(a, b, 0);                   // x[b] >= x[a]
        }
    }

    // ---- iterative Tarjan SCC -------------------------------------------
    int timer = 0, sp = 0, ncomp = 0;
    memset(dfn, 0, sizeof(int) * (n + 1));
    memset(instk, 0, sizeof(int) * (n + 1));
    for (int s = 1; s <= n; s++) {
        if (dfn[s]) continue;
        int fp = 0;
        dfn[s] = low[s] = ++timer;
        instk[s] = 1; stk[sp++] = s;
        fr_v[0] = s; fr_e[0] = head[s]; fp = 1;
        while (fp) {
            int v = fr_v[fp - 1];
            int e = fr_e[fp - 1];
            if (e != -1) {
                fr_e[fp - 1] = nxt[e];
                int u = to_[e];
                if (!dfn[u]) {
                    dfn[u] = low[u] = ++timer;
                    instk[u] = 1; stk[sp++] = u;
                    fr_v[fp] = u; fr_e[fp] = head[u]; fp++;
                } else if (instk[u]) {
                    if (dfn[u] < low[v]) low[v] = dfn[u];
                }
            } else {
                fp--;
                if (fp) {
                    int p = fr_v[fp - 1];
                    if (low[v] < low[p]) low[p] = low[v];
                }
                if (low[v] == dfn[v]) {
                    int u;
                    do {
                        u = stk[--sp];
                        instk[u] = 0;
                        comp[u] = ncomp;
                    } while (u != v);
                    ncomp++;
                }
            }
        }
    }

    // ---- feasibility: a w=1 edge inside one SCC is a positive cycle ------
    for (int v = 1; v <= n; v++) {
        for (int e = head[v]; e != -1; e = nxt[e]) {
            if (wt[e] == 1 && comp[v] == comp[to_[e]]) {
                printf("-1\n");
                return 0;
            }
        }
    }

    // ---- condensation DAG ------------------------------------------------
    memset(chead, -1, sizeof(int) * ncomp);
    memset(cindeg, 0, sizeof(int) * ncomp);
    ccnt = 0;
    for (int v = 1; v <= n; v++) {
        int cv = comp[v];
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int cu = comp[to_[e]];
            if (cu == cv) continue;             // internal 0-edges are free
            cnxt[ccnt] = chead[cv]; cto[ccnt] = cu; cw[ccnt] = wt[e];
            chead[cv] = ccnt++;
            cindeg[cu]++;
        }
    }

    // ---- longest path over the DAG (Kahn) --------------------------------
    for (int c = 0; c < ncomp; c++) dp[c] = 1;  // base x[i] >= 1
    int qh = 0, qt = 0;
    for (int c = 0; c < ncomp; c++)
        if (cindeg[c] == 0) q[qt++] = c;
    while (qh < qt) {
        int c = q[qh++];
        for (int e = chead[c]; e != -1; e = cnxt[e]) {
            int d = cto[e];
            int cand = dp[c] + cw[e];
            if (cand > dp[d]) dp[d] = cand;
            if (--cindeg[d] == 0) q[qt++] = d;
        }
    }

    long long ans = 0;
    for (int v = 1; v <= n; v++) ans += dp[comp[v]];
    printf("%lld\n", ans);
    return 0;
}
