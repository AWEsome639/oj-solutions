#include <bits/stdc++.h>
using namespace std;
// bzoj#P1941 [Sdoi2010] Hide and Seek
// ans = min_i ( max_{j!=i} |xi-xj|+|yi-yj| - min_{j!=i} |xi-xj|+|yi-yj| )
// far: 4 linear transforms; near: 4 quadrant sweeps, Fenwick over compressed y
// keeping the two smallest values (to drop the point itself), O(n log n).

static const int MAXN = 500005;
static const int INF = 0x3f3f3f3f;

static int n, m;
static int xs[MAXN], ys[MAXN], rk[MAXN], rk2[MAXN], ord[MAXN], mind[MAXN], ytmp[MAXN];

static int b1[MAXN], b2[MAXN];

static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
static inline bool readInt(int &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = neg ? -v : v;
    return true;
}

static inline void insertTwo(int &a, int &b, int v) {
    if (v < a) { b = a; a = v; }
    else if (v < b) b = v;
}

static inline void bitUpdate(int pos, int v) {
    for (int p = pos + 1; p <= m; p += p & (-p)) insertTwo(b1[p], b2[p], v);
}

static inline void bitQuery(int pos, int &ra, int &rb) {
    ra = INF; rb = INF;
    for (int p = pos + 1; p > 0; p -= p & (-p)) {
        int c1 = b1[p];
        if (c1 == INF) continue;
        int c2 = b2[p];
        if (c1 < ra) { int old = ra; ra = c1; rb = (c2 < old) ? c2 : old; }
        else if (c1 == ra) { if (c2 < rb) rb = c2; }
        else { if (c1 < rb) rb = c1; }
    }
}

int main() {
    if (!readInt(n)) return 0;
    if (n <= 0) return 0;
    for (int i = 0; i < n; i++) { readInt(xs[i]); readInt(ys[i]); ytmp[i] = ys[i]; }
    sort(ytmp, ytmp + n);
    m = (int)(unique(ytmp, ytmp + n) - ytmp);
    for (int i = 0; i < n; i++) {
        int r = (int)(lower_bound(ytmp, ytmp + m, ys[i]) - ytmp);
        rk[i] = r; rk2[i] = m - 1 - r;
    }
    for (int i = 0; i < n; i++) ord[i] = i;
    sort(ord, ord + n, [](int a, int b) { return xs[a] > xs[b]; });
    memset(mind, 0x3f, sizeof(int) * n);

    for (int mode = 0; mode < 4; mode++) {
        fill(b1, b1 + m + 1, INF);
        fill(b2, b2 + m + 1, INF);
        bool prefix = (mode == 2 || mode == 3);
        int i = 0;
        while (i < n) {
            int j = i, xv = xs[ord[i]];
            while (j < n && xs[ord[j]] == xv) j++;
            for (int k = i; k < j; k++) {
                int id = ord[k];
                int v;
                switch (mode) {
                    case 0: v = xs[id] + ys[id]; break;
                    case 1: v = -xs[id] + ys[id]; break;
                    case 2: v = xs[id] - ys[id]; break;
                    default: v = -xs[id] - ys[id]; break;
                }
                if (prefix) bitUpdate(rk[id], v); else bitUpdate(rk2[id], v);
            }
            for (int k = i; k < j; k++) {
                int id = ord[k];
                int self;
                switch (mode) {
                    case 0: self = xs[id] + ys[id]; break;
                    case 1: self = -xs[id] + ys[id]; break;
                    case 2: self = xs[id] - ys[id]; break;
                    default: self = -xs[id] - ys[id]; break;
                }
                int a1, a2;
                if (prefix) bitQuery(rk[id], a1, a2); else bitQuery(rk2[id], a1, a2);
                int v = (a1 == self) ? a2 : a1;
                if (v < INF) { int cand = v - self; if (cand < mind[id]) mind[id] = cand; }
            }
            i = j;
        }
        if (mode != 3) for (int a = 0, b = n - 1; a < b; a++, b--) { int t = ord[a]; ord[a] = ord[b]; ord[b] = t; }
    }

    int mx[4] = { -INF, -INF, -INF, -INF };
    for (int i = 0; i < n; i++) {
        int s0 = xs[i] + ys[i], s1 = -xs[i] + ys[i], s2 = xs[i] - ys[i], s3 = -xs[i] - ys[i];
        if (s0 > mx[0]) mx[0] = s0; if (s1 > mx[1]) mx[1] = s1; if (s2 > mx[2]) mx[2] = s2; if (s3 > mx[3]) mx[3] = s3;
    }
    int ans = INF;
    for (int i = 0; i < n; i++) {
        int s0 = xs[i] + ys[i], s1 = -xs[i] + ys[i], s2 = xs[i] - ys[i], s3 = -xs[i] - ys[i];
        int far = mx[0] - s0;
        if (mx[1] - s1 > far) far = mx[1] - s1;
        if (mx[2] - s2 > far) far = mx[2] - s2;
        if (mx[3] - s3 > far) far = mx[3] - s3;
        int v = far - mind[i];
        if (v < ans) ans = v;
    }
    printf("%d\n", ans);
    return 0;
}
