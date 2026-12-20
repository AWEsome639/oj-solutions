#include <bits/stdc++.h>
using namespace std;

// P3261: knights climb a rooted tree of cities.
// Leftist heap with lazy add/mul tags, heaps merged from leaves to root.

static const int MAXN = 300005;
static const long long LIM = 4000000000000000000LL; // 4e18, above any stated bound

int n, m;
long long h[MAXN];
int fa[MAXN];
int tp[MAXN];
long long tv[MAXN];
int dep[MAXN];

// leftist heap arrays (shared by city heaps and knight nodes)
int lch[MAXN], rch[MAXN], npl[MAXN];
long long val[MAXN];
long long lm[MAXN], la[MAXN];
int heapp[MAXN];

int startCity[MAXN];
int killed[MAXN];
int kAns[MAXN];

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

inline int gc_() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

inline bool readLL(long long &x) {
    int c = gc_();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc_();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc_(); }
    long long r = 0;
    while (c >= '0' && c <= '9') { r = r * 10 + (c - '0'); c = gc_(); }
    x = neg ? -r : r;
    return true;
}

inline long long cl128(__int128 x) {
    if (x > (__int128)LIM) return LIM;
    if (x < -(__int128)LIM) return -LIM;
    return (long long)x;
}

inline void applyTag(int x, long long mul, long long add) {
    if (!x) return;
    val[x] = cl128((__int128)val[x] * mul + add);
    lm[x] = cl128((__int128)lm[x] * mul);
    la[x] = cl128((__int128)la[x] * mul + add);
}

inline void pushdown(int x) {
    if (lm[x] != 1 || la[x] != 0) {
        if (lch[x]) applyTag(lch[x], lm[x], la[x]);
        if (rch[x]) applyTag(rch[x], lm[x], la[x]);
        lm[x] = 1;
        la[x] = 0;
    }
}

int mergeHeap(int x, int y) {
    if (!x || !y) return x + y;
    if (val[x] > val[y]) { int t = x; x = y; y = t; }
    pushdown(x);
    rch[x] = mergeHeap(rch[x], y);
    if (npl[lch[x]] < npl[rch[x]]) { int t = lch[x]; lch[x] = rch[x]; rch[x] = t; }
    npl[x] = npl[rch[x]] + 1;
    return x;
}

static char obuf[1 << 20];
static int opos = 0;

inline void flushOut() {
    if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; }
}

inline void writeInt(int x) {
    if (opos > (1 << 20) - 16) flushOut();
    if (x == 0) { obuf[opos++] = '0'; obuf[opos++] = '\n'; return; }
    char tmp[16];
    int t = 0;
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) obuf[opos++] = tmp[--t];
    obuf[opos++] = '\n';
}

int main() {
    long long t;
    if (!readLL(t)) return 0;
    n = (int)t;
    readLL(t);
    m = (int)t;

    for (int i = 1; i <= n; ++i) readLL(h[i]);

    dep[1] = 1;
    for (int i = 2; i <= n; ++i) {
        long long f, a, v;
        readLL(f);
        readLL(a);
        readLL(v);
        fa[i] = (int)f;
        tp[i] = (int)a;
        tv[i] = v;
        dep[i] = dep[fa[i]] + 1;
    }

    for (int i = 1; i <= m; ++i) {
        long long s, c;
        readLL(s);
        readLL(c);
        val[i] = s;
        lm[i] = 1;
        la[i] = 0;
        lch[i] = 0;
        rch[i] = 0;
        npl[i] = 1;
        startCity[i] = (int)c;
        heapp[(int)c] = mergeHeap(heapp[(int)c], i);
    }

    for (int u = n; u >= 2; --u) {
        while (heapp[u] && val[heapp[u]] < h[u]) {
            int k = heapp[u];
            pushdown(k);
            heapp[u] = mergeHeap(lch[k], rch[k]);
            lch[k] = 0;
            rch[k] = 0;
            ++killed[u];
            kAns[k] = dep[startCity[k]] - dep[u];
        }
        if (heapp[u]) {
            if (tp[u] == 0) applyTag(heapp[u], 1, tv[u]);
            else applyTag(heapp[u], tv[u], 0);
            heapp[fa[u]] = mergeHeap(heapp[fa[u]], heapp[u]);
            heapp[u] = 0;
        }
    }

    while (heapp[1] && val[heapp[1]] < h[1]) {
        int k = heapp[1];
        pushdown(k);
        heapp[1] = mergeHeap(lch[k], rch[k]);
        lch[k] = 0;
        rch[k] = 0;
        ++killed[1];
        kAns[k] = dep[startCity[k]] - dep[1];
    }
    while (heapp[1]) {
        int k = heapp[1];
        pushdown(k);
        heapp[1] = mergeHeap(lch[k], rch[k]);
        lch[k] = 0;
        rch[k] = 0;
        kAns[k] = dep[startCity[k]] - dep[1] + 1;
    }

    for (int i = 1; i <= n; ++i) writeInt(killed[i]);
    for (int i = 1; i <= m; ++i) writeInt(kAns[i]);
    flushOut();
    return 0;
}
