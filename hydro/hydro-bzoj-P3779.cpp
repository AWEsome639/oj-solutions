#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static const int LOGN = 17;

static int n, m;
static int ehead[MAXN], enxt[MAXN << 1], eto[MAXN << 1], ecnt = 0;

static int fpar[MAXN], depv[MAXN], tin[MAXN], toutv[MAXN], euler[MAXN];
static int upr[LOGN][MAXN];

static int lc[MAXN], rc[MAXN], lfa[MAXN];
static int mnv[MAXN], mxv[MAXN];
static unsigned char rv[MAXN];
static int sstk[MAXN];
static int splstk[MAXN];

static long long bt1[MAXN + 2], bt2[MAXN + 2];
static long long gadd = 0;

static char obuf[1 << 22];
static int opos = 0;

static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline bool readInt(int &out) {
    int c = gc();
    while (c >= 0 && c <= ' ') c = gc();
    if (c < 0) return false;
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = (int)(sgn * v);
    return true;
}

static inline bool readWord(char *b) {
    int c = gc();
    while (c >= 0 && c <= ' ') c = gc();
    if (c < 0) return false;
    int i = 0;
    while (c > ' ' && i < 15) { b[i++] = (char)c; c = gc(); }
    b[i] = 0;
    return true;
}

static inline void addEdge(int u, int v) {
    ++ecnt;
    eto[ecnt] = v;
    enxt[ecnt] = ehead[u];
    ehead[u] = ecnt;
}

static inline void bitadd(long long *t, int i, long long v) {
    if (i <= 0) return;
    for (; i <= n; i += (i & -i)) t[i] += v;
}

static inline long long bitsum(long long *t, int i) {
    long long s = 0;
    for (; i > 0; i -= (i & -i)) s += t[i];
    return s;
}

static inline void rangeAdd(int l, int r, long long v) {
    if (l > r) return;
    bitadd(bt1, l, v);
    bitadd(bt1, r + 1, -v);
    bitadd(bt2, l, v * (long long)(l - 1));
    bitadd(bt2, r + 1, -v * (long long)r);
}

static inline long long prefixSum(int k) {
    if (k <= 0) return 0;
    return bitsum(bt1, k) * (long long)k - bitsum(bt2, k);
}

static inline long long rawRange(int l, int r) {
    if (l > r) return 0;
    return prefixSum(r) - prefixSum(l - 1);
}

static inline long long qsum(int l, int r) {
    if (l > r) return 0;
    return rawRange(l, r) + gadd * (long long)(r - l + 1);
}

static inline long long qall() {
    return rawRange(1, n) + gadd * (long long)n;
}

static inline bool isroot(int x) {
    int f = lfa[x];
    return lc[f] != x && rc[f] != x;
}

static inline void pushupLct(int x) {
    mnv[x] = lc[x] ? mnv[lc[x]] : x;
    mxv[x] = rc[x] ? mxv[rc[x]] : x;
}

static inline void applyRev(int x) {
    if (!x) return;
    rv[x] = (unsigned char)(rv[x] ^ 1u);
    int t = lc[x];
    lc[x] = rc[x];
    rc[x] = t;
    t = mnv[x];
    mnv[x] = mxv[x];
    mxv[x] = t;
}

static inline void pushdown(int x) {
    if (rv[x]) {
        applyRev(lc[x]);
        applyRev(rc[x]);
        rv[x] = 0;
    }
}

static inline void rotateOne(int x) {
    int y = lfa[x], z = lfa[y];
    int k = (rc[y] == x);
    int w = k ? lc[x] : rc[x];
    if (!isroot(y)) {
        if (lc[z] == y) lc[z] = x; else rc[z] = x;
    }
    lfa[x] = z;
    if (k) { lc[x] = y; rc[y] = w; }
    else { rc[x] = y; lc[y] = w; }
    lfa[y] = x;
    if (w) lfa[w] = y;
    pushupLct(y);
    pushupLct(x);
}

static void splay(int x) {
    int t = 0, y = x;
    splstk[t++] = y;
    while (!isroot(y)) { y = lfa[y]; splstk[t++] = y; }
    while (t) pushdown(splstk[--t]);
    while (!isroot(x)) {
        int p = lfa[x], g = lfa[p];
        if (!isroot(p)) {
            if ((rc[g] == p) == (rc[p] == x)) rotateOne(p);
            else rotateOne(x);
        }
        rotateOne(x);
    }
}

static inline void compUpd(int u, int v, long long d) {
    if (fpar[v] == u) {
        rangeAdd(tin[v], toutv[v], d);
    } else {
        gadd += d;
        rangeAdd(tin[u], toutv[u], -d);
    }
}

static void accessLct(int x0) {
    int x = x0, y = 0;
    while (x) {
        splay(x);
        int o = rc[x] ? mnv[rc[x]] : 0;
        int ny = y ? mnv[y] : 0;
        if (o) compUpd(x, o, 1);
        if (ny) compUpd(x, ny, -1);
        rc[x] = y;
        pushupLct(x);
        y = x;
        x = lfa[x];
    }
    splay(x0);
}

static inline int jumpUp(int v, int k) {
    int i = 0;
    while (k) {
        if (k & 1) v = upr[i][v];
        k >>= 1;
        ++i;
    }
    return v;
}

int main() {
    if (!readInt(n)) return 0;
    if (n <= 0) return 0;
    readInt(m);
    for (int i = 1; i < n; ++i) {
        int u, v;
        if (!readInt(u)) break;
        if (!readInt(v)) break;
        addEdge(u, v);
        addEdge(v, u);
    }

    for (int i = 1; i <= n; ++i) euler[i] = ehead[i];
    int timer = 0;
    int sp = 0;
    sstk[sp++] = 1;
    fpar[1] = 0;
    depv[1] = 0;
    tin[1] = ++timer;
    while (sp) {
        int u = sstk[sp - 1];
        int e = euler[u];
        if (e) {
            euler[u] = enxt[e];
            int v = eto[e];
            if (v == fpar[u]) continue;
            fpar[v] = u;
            depv[v] = depv[u] + 1;
            tin[v] = ++timer;
            sstk[sp++] = v;
        } else {
            toutv[u] = timer;
            --sp;
        }
    }

    upr[0][1] = 0;
    for (int v = 2; v <= n; ++v) upr[0][v] = fpar[v];
    for (int k = 1; k < LOGN; ++k) {
        const int *p = upr[k - 1];
        int *q = upr[k];
        q[0] = 0;
        for (int v = 1; v <= n; ++v) q[v] = p[p[v]];
    }

    for (int v = 1; v <= n; ++v) {
        rangeAdd(tin[v], tin[v], (long long)depv[v] + 1);
    }

    for (int v = 1; v <= n; ++v) {
        lc[v] = rc[v] = 0;
        lfa[v] = fpar[v];
        rv[v] = 0;
        mnv[v] = mxv[v] = v;
    }

    int root = 1;
    char wbuf[16];
    for (int i = 0; i < m; ++i) {
        if (!readWord(wbuf)) break;
        int x;
        if (!readInt(x)) break;
        int kind = wbuf[2];
        if (kind == 'L') {
            accessLct(x);
        } else if (kind == 'C') {
            accessLct(x);
            applyRev(x);
            root = x;
        } else {
            long long s;
            long long sz;
            if (x == root) {
                s = qall();
                sz = (long long)n;
            } else if (tin[x] <= tin[root] && tin[root] <= toutv[x]) {
                int c = jumpUp(root, depv[root] - depv[x] - 1);
                s = qall() - qsum(tin[c], toutv[c]);
                sz = (long long)(n - (toutv[c] - tin[c] + 1));
            } else {
                s = qsum(tin[x], toutv[x]);
                sz = (long long)(toutv[x] - tin[x] + 1);
            }
            int len = snprintf(obuf + opos, sizeof(obuf) - (size_t)opos, "%.10f\n", (double)s / (double)sz);
            opos += len;
            if (opos > (int)sizeof(obuf) - 64) {
                fwrite(obuf, 1, (size_t)opos, stdout);
                opos = 0;
            }
        }
    }
    if (opos) fwrite(obuf, 1, (size_t)opos, stdout);
    return 0;
}
