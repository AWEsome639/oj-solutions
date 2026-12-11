/*
 * bzoj 3036 / luogu P4316 : "The Home of the Green Frog"
 *
 * Given a DAG (n vertices, m arcs, arc length c), a frog starts at vertex 1
 * and walks to vertex n.  At every vertex it picks one of the outgoing arcs
 * uniformly at random.  Print the expected total length, rounded to 2 decimals.
 *
 * Let E[u] be the expected remaining length from u.  Then
 *     E[n] = 0,   E[u] = (sum over arcs u->v of (c + E[v])) / outdeg(u).
 * A reverse topological order makes every E[v] available before E[u].
 * Kahn's algorithm gives that order in O(n + m); the DP is O(n + m).
 *
 * Constraints: n <= 1e5, m <= 2n, 0 <= c <= 1e9.
 */
#include <cstdio>

static const int MAXN = 100005;
static const int MAXM = 200005;

static int head[MAXN], nxt[MAXM], to[MAXM], wgt[MAXM];
static int indeg[MAXN], outdeg[MAXN];
static int que[MAXN], order[MAXN];
static long double f[MAXN];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    int ecnt = 0;
    for (int i = 0; i < m; ++i) {
        int a, b, c;
        if (scanf("%d %d %d", &a, &b, &c) != 3) return 0;
        ++ecnt;
        to[ecnt] = b;
        wgt[ecnt] = c;
        nxt[ecnt] = head[a];
        head[a] = ecnt;
        ++outdeg[a];
        ++indeg[b];
    }

    /* Kahn's topological order. */
    int qh = 0, qt = 0, cnt = 0;
    for (int i = 1; i <= n; ++i)
        if (indeg[i] == 0) que[qt++] = i;
    while (qh < qt) {
        int u = que[qh++];
        order[cnt++] = u;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (--indeg[v] == 0) que[qt++] = v;
        }
    }

    /* Reverse topological order: successors are solved before u. */
    for (int i = cnt - 1; i >= 0; --i) {
        int u = order[i];
        if (outdeg[u] == 0) {
            f[u] = 0.0L;
            continue;
        }
        long double s = 0.0L;
        for (int e = head[u]; e; e = nxt[e])
            s += (long double)wgt[e] + f[to[e]];
        f[u] = s / (long double)outdeg[u];
    }

    /* Tiny epsilon keeps exact .xx5 ties on the "round half up" side. */
    printf("%.2Lf\n", f[1] + 1e-9L);
    return 0;
}
