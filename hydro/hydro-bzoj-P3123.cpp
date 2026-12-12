#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 80005;
static const int MAXE = 200005;
static const int MAXLOG = 17;
static const int POOL = 16000000;

int n, m, T, V;
int val[MAXN], sv[MAXN], posi[MAXN];

int head[MAXN], nxt[MAXE * 2], ev[MAXE * 2], ecnt;
int par[MAXN], dep[MAXN], up[MAXN][MAXLOG + 2];
int dsu[MAXN], sz[MAXN], rt[MAXN];

int *lc, *rc, *sm, tot;

static inline void addEdge(int u, int v) {
    ++ecnt; ev[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt;
}

int insert(int old, int l, int r, int pos) {
    int root = ++tot;
    lc[root] = lc[old]; rc[root] = rc[old]; sm[root] = sm[old] + 1;
    int cur = root, o = old;
    while (l < r) {
        int mid = (l + r) >> 1;
        int w = ++tot;
        if (pos <= mid) {
            int ch = lc[o];
            lc[w] = lc[ch]; rc[w] = rc[ch]; sm[w] = sm[ch] + 1;
            lc[cur] = w; o = ch; r = mid;
        } else {
            int ch = rc[o];
            lc[w] = lc[ch]; rc[w] = rc[ch]; sm[w] = sm[ch] + 1;
            rc[cur] = w; o = ch; l = mid + 1;
        }
        cur = w;
    }
    return root;
}

int findroot(int x) {
    while (dsu[x] != x) { dsu[x] = dsu[dsu[x]]; x = dsu[x]; }
    return x;
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) { int t = u; u = v; v = t; }
    int d = dep[u] - dep[v];
    for (int j = MAXLOG; j >= 0; --j) if ((d >> j) & 1) u = up[u][j];
    if (u == v) return u;
    for (int j = MAXLOG; j >= 0; --j)
        if (up[u][j] != up[v][j]) { u = up[u][j]; v = up[v][j]; }
    return up[u][0];
}

int queryKth(int u, int v, int k) {
    int w = lca(u, v);
    int a = rt[u], b = rt[v], c = rt[w], d = rt[par[w]];
    int L = 1, R = V;
    while (L < R) {
        int mid = (L + R) >> 1;
        int cnt = sm[lc[a]] + sm[lc[b]] - sm[lc[c]] - sm[lc[d]];
        if (k <= cnt) {
            a = lc[a]; b = lc[b]; c = lc[c]; d = lc[d]; R = mid;
        } else {
            k -= cnt;
            a = rc[a]; b = rc[b]; c = rc[c]; d = rc[d]; L = mid + 1;
        }
    }
    return sv[L];
}

int stBuf[MAXN], stPar[MAXN];

void build(int s, int p0) {
    int top = 0;
    stBuf[top] = s; stPar[top] = p0; ++top;
    while (top > 0) {
        --top;
        int v = stBuf[top], p = stPar[top];
        par[v] = p;
        dep[v] = dep[p] + 1;
        up[v][0] = p;
        for (int j = 1; j <= MAXLOG; ++j) up[v][j] = up[up[v][j - 1]][j - 1];
        rt[v] = insert(rt[p], 1, V, posi[v]);
        for (int e = head[v]; e; e = nxt[e]) {
            int w = ev[e];
            if (w == p) continue;
            stBuf[top] = w; stPar[top] = v; ++top;
        }
    }
}

int main() {
    lc = (int *)calloc((size_t)POOL, sizeof(int));
    rc = (int *)calloc((size_t)POOL, sizeof(int));
    sm = (int *)calloc((size_t)POOL, sizeof(int));
    if (!lc || !rc || !sm) return 0;

    int testcase;
    if (scanf("%d", &testcase) != 1) return 0;
    if (scanf("%d %d %d", &n, &m, &T) != 3) return 0;

    for (int i = 1; i <= n; ++i) { if (scanf("%d", &val[i]) != 1) return 0; sv[i] = val[i]; }
    sort(sv + 1, sv + n + 1);
    V = (int)(unique(sv + 1, sv + n + 1) - sv - 1);
    for (int i = 1; i <= n; ++i)
        posi[i] = (int)(lower_bound(sv + 1, sv + V + 1, val[i]) - sv);

    for (int i = 1; i <= n; ++i) { head[i] = 0; dsu[i] = i; sz[i] = 1; dep[i] = -1; up[i][0] = 0; }
    ecnt = 0;
    for (int i = 0; i < m; ++i) {
        int u, v; if (scanf("%d %d", &u, &v) != 2) return 0;
        addEdge(u, v); addEdge(v, u);
        int ru = findroot(u), rv = findroot(v);
        if (ru != rv) { if (sz[ru] < sz[rv]) { int t = ru; ru = rv; rv = t; } dsu[rv] = ru; sz[ru] += sz[rv]; }
    }

    tot = 0;
    dep[0] = -1;
    for (int j = 0; j <= MAXLOG; ++j) up[0][j] = 0;
    rt[0] = 0;

    for (int s = 1; s <= n; ++s)
        if (dep[s] == -1) build(s, 0);

    int last = 0;
    char op[8];
    for (int i = 0; i < T; ++i) {
        if (scanf("%s", op) != 1) break;
        if (op[0] == 'Q') {
            int x, y, k;
            if (scanf("%d %d %d", &x, &y, &k) != 3) break;
            x ^= last; y ^= last; k ^= last;
            last = queryKth(x, y, k);
            printf("%d\n", last);
        } else {
            int x, y;
            if (scanf("%d %d", &x, &y) != 2) break;
            x ^= last; y ^= last;
            int rx = findroot(x), ry = findroot(y);
            if (rx == ry) continue;
            if (sz[rx] < sz[ry]) { int t = x; x = y; y = t; t = rx; rx = ry; ry = t; }
            addEdge(x, y); addEdge(y, x);
            build(y, x);
            dsu[ry] = rx; sz[rx] += sz[ry];
        }
    }
    return 0;
}
