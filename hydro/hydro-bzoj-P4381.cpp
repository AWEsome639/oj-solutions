#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 50005;
static const int LOG = 17;

static int n;
static int a[MAXN];
static int head[MAXN], enxt[MAXN * 2], eto[MAXN * 2], ecnt;

static int par[MAXN], dep[MAXN], que[MAXN];
static int up_[LOG][MAXN];

static int Sarr[MAXN];
static int prevArr[MAXN], curArr[MAXN];

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c < '0' || c > '9') {
        if (c == -1) return 0;
        c = gc();
    }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

static inline void addEdge(int u, int v) {
    ++ecnt; eto[ecnt] = v; enxt[ecnt] = head[u]; head[u] = ecnt;
}

static inline int kthAnc(int v, int k) {
    for (int b = 0; b < LOG; ++b)
        if ((k >> b) & 1) v = up_[b][v];
    return v;
}

static inline int lca(int u, int v) {
    if (dep[u] < dep[v]) { int t = u; u = v; v = t; }
    u = kthAnc(u, dep[u] - dep[v]);
    if (u == v) return u;
    for (int b = LOG - 1; b >= 0; --b)
        if (up_[b][u] != up_[b][v]) { u = up_[b][u]; v = up_[b][v]; }
    return par[u];
}

int main() {
    n = readInt();
    if (n < 1) return 0;
    for (int i = 1; i <= n; ++i) a[i] = readInt();
    for (int i = 1; i <= n; ++i) head[i] = 0;
    ecnt = 0;
    for (int i = 1; i < n; ++i) {
        int u = readInt(), v = readInt();
        addEdge(u, v); addEdge(v, u);
    }
    /* BFS order: que[1..n], ancestors always precede descendants */
    int qh = 1, qt = 1;
    par[1] = 0; dep[1] = 0; que[1] = 1;
    while (qh <= qt) {
        int u = que[qh++];
        for (int e = head[u]; e; e = enxt[e]) {
            int v = eto[e];
            if (v == par[u]) continue;
            par[v] = u; dep[v] = dep[u] + 1; que[++qt] = v;
        }
    }
    for (int v = 0; v <= n; ++v) up_[0][v] = par[v];
    for (int b = 1; b < LOG; ++b)
        for (int v = 1; v <= n; ++v) up_[b][v] = up_[b - 1][up_[b - 1][v]];

    static int B[MAXN], C[MAXN];
    for (int i = 1; i <= n; ++i) B[i] = readInt();
    for (int i = 1; i <= n - 1; ++i) C[i] = readInt();

    static long long ans[MAXN];
    int maxc = 1;
    for (int i = 1; i <= n - 1; ++i) if (C[i] > maxc) maxc = C[i];
    int K = n - 1 < 1000 ? n - 1 : 1000;
    if (maxc < K) K = maxc;
    static vector<int> buckets[1005];
    for (int i = 1; i <= n - 1; ++i) {
        if (C[i] <= K) buckets[C[i]].push_back(i);
    }

    int *pPrev = prevArr, *pCur = curArr;
    for (int x = 0; x <= n; ++x) pPrev[x] = x;   /* anc_0 = identity */
    for (int k = 1; k <= K; ++k) {
        pCur[0] = 0; Sarr[0] = 0;
        for (int i = 1; i <= n; ++i) {
            int x = que[i];
            int c = pPrev[par[x]];               /* k-th ancestor of x */
            pCur[x] = c;
            Sarr[x] = a[x] + (c ? Sarr[c] : 0);  /* sum along k-steps to root */
        }
        for (size_t t = 0; t < buckets[k].size(); ++t) {
            int idx = buckets[k][t];
            int u = B[idx], v = B[idx + 1];
            int w = lca(u, v);
            int l = dep[u] - dep[w], r = dep[v] - dep[w];
            long long s1 = Sarr[u];
            int y1 = kthAnc(u, (l / k + 1) * k);
            if (y1) s1 -= Sarr[y1];
            long long s2 = Sarr[v];
            int y2 = kthAnc(v, (r / k + 1) * k);
            if (y2) s2 -= Sarr[y2];
            ans[idx] = s1 + s2 - ((l % k == 0) ? a[w] : 0);
        }
        int *tp = pPrev; pPrev = pCur; pCur = tp;
    }

    for (int i = 1; i <= n - 1; ++i) {
        if (C[i] <= K) continue;
        int u = B[i], v = B[i + 1], k = C[i];
        int w = lca(u, v);
        int l = dep[u] - dep[w], r = dep[v] - dep[w];
        int d = l + r;
        long long s = 0;
        for (int j = 0; j <= d; j += k) {
            int node = (j <= l) ? kthAnc(u, j) : kthAnc(v, d - j);
            s += a[node];
        }
        ans[i] = s;
    }

    for (int i = 1; i <= n - 1; ++i) printf("%lld\n", ans[i]);
    return 0;
}
