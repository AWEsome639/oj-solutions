#include <bits/stdc++.h>
using namespace std;

static const int MAXM = 200005;
static const int MAXH = 400005;
static const int MAXINS = 7500005;

static int n, m, T;
static int eu[MAXM], ev[MAXM], es[MAXM], ee[MAXM];
static int head[MAXH], nxt[MAXINS], eid[MAXINS], cnt;
static int par[MAXM], siz[MAXM], xr_[MAXM];
static int hstP[MAXM], hstU[MAXM], hstS[MAXM], hs;
static char ans[MAXM];

static char ibuf[1 << 16];
static int bl = 0, bp = 0;
static inline int gc() {
    if (bp == bl) { bl = (int)fread(ibuf, 1, sizeof(ibuf), stdin); bp = 0; if (bl <= 0) return -1; }
    return ibuf[bp++];
}
static inline int rd() {
    int c = gc();
    while (c < '0' || c > '9') { if (c == -1) return -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

static inline void addEdge(int node, int id) {
    nxt[cnt] = head[node]; eid[cnt] = id; head[node] = cnt++;
}

static void ins(int node, int l, int r, int ql, int qr, int id) {
    if (ql <= l && r <= qr) { addEdge(node, id); return; }
    int mid = (l + r) >> 1;
    if (ql <= mid) ins(node << 1, l, mid, ql, qr, id);
    if (qr > mid) ins(node << 1 | 1, mid + 1, r, ql, qr, id);
}

static inline bool unite(int u, int v) {
    int pu = u, du = 0;
    while (par[pu] != pu) { du ^= xr_[pu]; pu = par[pu]; }
    int pv = v, dv = 0;
    while (par[pv] != pv) { dv ^= xr_[pv]; pv = par[pv]; }
    if (pu == pv) return (du ^ dv) == 1;
    if (siz[pu] < siz[pv]) { swap(pu, pv); swap(du, dv); }
    hstP[hs] = pv; hstU[hs] = pu; hstS[hs] = siz[pu]; ++hs;
    par[pv] = pu; xr_[pv] = du ^ dv ^ 1; siz[pu] += siz[pv];
    return true;
}

static bool bad;

static void dfs(int node, int l, int r) {
    int save = hs;
    bool old = bad;
    for (int i = head[node]; i != -1; i = nxt[i]) {
        int id = eid[i];
        if (!unite(eu[id], ev[id])) bad = true;
    }
    if (bad) {
        for (int t = l; t <= r; ++t) ans[t] = 'N';
    } else if (l == r) {
        ans[l] = 'Y';
    } else {
        int mid = (l + r) >> 1;
        dfs(node << 1, l, mid);
        dfs(node << 1 | 1, mid + 1, r);
    }
    while (hs > save) { --hs; par[hstP[hs]] = hstP[hs]; xr_[hstP[hs]] = 0; siz[hstU[hs]] = hstS[hs]; }
    bad = old;
}

int main() {
    n = rd(); m = rd(); T = rd();
    if (n <= 0) n = 1;
    for (int i = 1; i <= m; ++i) {
        int u = rd(), v = rd(), s = rd(), e = rd();
        eu[i] = u; ev[i] = v; es[i] = s; ee[i] = e;
    }
    if (T <= 0) return 0;
    for (int i = 1; i <= n; ++i) { par[i] = i; siz[i] = 1; xr_[i] = 0; }
    for (int i = 0; i < MAXH; ++i) head[i] = -1;
    for (int i = 1; i <= m; ++i) {
        if (eu[i] < 1 || eu[i] > n) continue;
        if (ev[i] < 1 || ev[i] > n) continue;
        int s = es[i], e = ee[i];
        if (s < 0) s = 0;
        if (e > T) e = T;
        if (s >= e) continue;
        ins(1, 0, T - 1, s, e - 1, i);
    }
    bad = false;
    dfs(1, 0, T - 1);
    static char obuf[MAXM * 4 + 16];
    int o = 0;
    for (int t = 0; t < T; ++t) {
        if (ans[t] == 'Y') { obuf[o++] = 'Y'; obuf[o++] = 'e'; obuf[o++] = 's'; obuf[o++] = '\n'; }
        else { obuf[o++] = 'N'; obuf[o++] = 'o'; obuf[o++] = '\n'; }
    }
    fwrite(obuf, 1, o, stdout);
    return 0;
}
