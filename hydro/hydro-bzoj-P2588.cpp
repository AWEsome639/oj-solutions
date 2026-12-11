#include <bits/stdc++.h>
using namespace std;

/*
 * bzoj-P2588  Spoj 10628. Count on a tree   (Hydro ID 2138, 1000ms / 256MiB)
 *
 * Given a tree of N nodes, each with a weight.  M queries (u,v,k):
 * answer the k-th smallest weight on the simple path u..v, where the
 * query's u is given xor-ed with the previous answer (lastans, initially 0).
 *
 * Method:
 *   - root the tree at 1; rank-compress the weights into 1..U
 *   - persistent segment tree over ranks, version[v] = version[parent[v]]
 *     plus one occurrence of rank[v] (built in BFS order)
 *   - on the path u..v the multiset is
 *         version[u] + version[v] - version[lca] - version[parent(lca)]
 *     so descending by left-child count gives the k-th smallest in O(log U)
 *   - LCA by binary lifting (iterative BFS, no deep recursion)
 *
 * Complexity O((N+M) log N) time, O(N log N) memory.
 */

static const int MAXN = 100005;
static const int LOGN = 18;
static const int MAXNODE = 2100000;

int n, m;
int wraw[MAXN];
int wval[MAXN];   /* sorted unique weights, 1-indexed */
int U;
int wrank[MAXN];

int head[MAXN], enxt[2 * MAXN], eto[2 * MAXN], ecnt;

int lc[MAXNODE], rc[MAXNODE], sm[MAXNODE], ntot;
int rt[MAXN];

int par[LOGN][MAXN];
int dep[MAXN];
int ord[MAXN];

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return 0;
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sign;
}

static inline void addEdge(int u, int v) {
    eto[++ecnt] = v; enxt[ecnt] = head[u]; head[u] = ecnt;
    eto[++ecnt] = u; enxt[ecnt] = head[v]; head[v] = ecnt;
}

/* persistent segment tree: insert pos into the copy of prev */
static int update(int prev, int l, int r, int pos) {
    int cur = ++ntot;
    lc[cur] = lc[prev];
    rc[cur] = rc[prev];
    sm[cur] = sm[prev] + 1;
    if (l == r) return cur;
    int mid = (l + r) >> 1;
    if (pos <= mid) lc[cur] = update(lc[prev], l, mid, pos);
    else            rc[cur] = update(rc[prev], mid + 1, r, pos);
    return cur;
}

/* k-th smallest among the four version differences */
static int kthNode(int a, int b, int c, int d, int k) {
    int l = 1, r = U;
    while (l < r) {
        int mid = (l + r) >> 1;
        int cl = sm[lc[a]] + sm[lc[b]] - sm[lc[c]] - sm[lc[d]];
        if (k <= cl) {
            a = lc[a]; b = lc[b]; c = lc[c]; d = lc[d];
            r = mid;
        } else {
            k -= cl;
            a = rc[a]; b = rc[b]; c = rc[c]; d = rc[d];
            l = mid + 1;
        }
    }
    return l;
}

static int lca(int u, int v) {
    if (dep[u] < dep[v]) { int t = u; u = v; v = t; }
    int diff = dep[u] - dep[v];
    for (int j = 0; j < LOGN; j++)
        if ((diff >> j) & 1) u = par[j][u];
    if (u == v) return u;
    for (int j = LOGN - 1; j >= 0; j--)
        if (par[j][u] != par[j][v]) { u = par[j][u]; v = par[j][v]; }
    return par[0][u];
}

int main() {
    n = readInt();
    m = readInt();
    for (int i = 1; i <= n; i++) wraw[i] = readInt();

    for (int i = 1; i <= n; i++) wval[i] = wraw[i];
    sort(wval + 1, wval + n + 1);
    U = (int)(unique(wval + 1, wval + n + 1) - (wval + 1));
    for (int i = 1; i <= n; i++)
        wrank[i] = (int)(lower_bound(wval + 1, wval + U + 1, wraw[i]) - wval);

    for (int i = 1; i <= n; i++) head[i] = 0;
    ecnt = 0;
    for (int i = 1; i < n; i++) {
        int u = readInt(), v = readInt();
        addEdge(u, v);
    }

    /* BFS from 1: parents, depth, order */
    for (int i = 1; i <= n; i++) par[0][i] = 0;
    int qh = 0, qt = 0;
    dep[1] = 0;
    par[0][1] = 0;
    ord[qt++] = 1;
    while (qh < qt) {
        int u = ord[qh++];
        for (int e = head[u]; e; e = enxt[e]) {
            int v = eto[e];
            if (v == par[0][u]) continue;
            par[0][v] = u;
            dep[v] = dep[u] + 1;
            ord[qt++] = v;
        }
    }

    /* persistent versions in BFS order */
    ntot = 0;
    lc[0] = rc[0] = sm[0] = 0;
    rt[0] = 0;
    for (int i = 0; i < qt; i++) {
        int v = ord[i];
        rt[v] = update(rt[par[0][v]], 1, U, wrank[v]);
    }

    for (int j = 1; j < LOGN; j++)
        for (int v = 1; v <= n; v++)
            par[j][v] = par[j - 1][par[j - 1][v]];

    int lastans = 0;
    for (int qi = 0; qi < m; qi++) {
        int u = readInt(), v = readInt(), k = readInt();
        u ^= lastans;
        int w = lca(u, v);
        int rk = kthNode(rt[u], rt[v], rt[w], rt[par[0][w]], k);
        int ans = wval[rk];
        lastans = ans;
        printf("%d", ans);
        if (qi + 1 < m) putchar('\n');
    }
    return 0;
}
