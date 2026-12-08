// UOJ #553 【UNR #4】己酸集合
// Query: count i with x_i^2 + (y_i - z)^2 <= R^2.
// Solution: static kd-tree over (x,y) with bounding-box min/max distance pruning.
// Standard IO, main reads stdin only.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

static const int MAXN = 12005;
static const int LEAF = 16;

static int n, Q;
static long long px[MAXN], py[MAXN];
static int order[MAXN];

// kd-tree arrays (at most 2*MAXN nodes)
static const int MAXNODE = 2 * MAXN + 8;
static int lc[MAXNODE], rc[MAXNODE], cnt[MAXNODE], ls[MAXNODE], le[MAXNODE];
static long long bx0[MAXNODE], bx1[MAXNODE], by0[MAXNODE], by1[MAXNODE];
static int nodeTot;

static void build(int id, int l, int r) {
    long long x0 = px[order[l]], x1 = x0, y0 = py[order[l]], y1 = y0;
    for (int i = l + 1; i < r; i++) {
        int p = order[i];
        if (px[p] < x0) x0 = px[p];
        if (px[p] > x1) x1 = px[p];
        if (py[p] < y0) y0 = py[p];
        if (py[p] > y1) y1 = py[p];
    }
    bx0[id] = x0; bx1[id] = x1; by0[id] = y0; by1[id] = y1;
    cnt[id] = r - l;
    lc[id] = rc[id] = -1;
    ls[id] = le[id] = -1;
    if (r - l <= LEAF) { ls[id] = l; le[id] = r; return; }
    int mid = (l + r) >> 1;
    if (x1 - x0 >= y1 - y0) {
        std::nth_element(order + l, order + mid, order + r,
                         [](int a, int b) { return px[a] < px[b]; });
    } else {
        std::nth_element(order + l, order + mid, order + r,
                         [](int a, int b) { return py[a] < py[b]; });
    }
    int a = nodeTot++, b = nodeTot++;
    lc[id] = a; rc[id] = b;
    build(a, l, mid);
    build(b, mid, r);
}

static inline long long sq(long long v) { return v * v; }

// stack for iterative traversal
static int stk[MAXNODE];

static int query(long long z, long long R2) {
    if (n == 0) return 0;
    int res = 0;
    int top = 0;
    stk[top++] = 0;
    while (top) {
        int id = stk[--top];
        long long a = bx0[id], b = bx1[id];
        long long dxmin = (a > 0) ? a : (b < 0 ? -b : 0);
        long long dxmax = std::max(a < 0 ? -a : a, b < 0 ? -b : b);
        long long c = by0[id], d = by1[id];
        long long dymin, dymax;
        if (z < c) { dymin = c - z; dymax = d - z; }
        else if (z > d) { dymin = z - d; dymax = z - c; }
        else { dymin = 0; dymax = std::max(d - z, z - c); }
        if (sq(dxmin) + sq(dymin) > R2) continue;          // whole box outside
        if (sq(dxmax) + sq(dymax) <= R2) { res += cnt[id]; continue; }  // whole box inside
        if (lc[id] < 0) {
            for (int i = ls[id]; i < le[id]; i++) {
                int p = order[i];
                if (sq(px[p]) + sq(py[p] - z) <= R2) res++;
            }
        } else {
            stk[top++] = lc[id];
            stk[top++] = rc[id];
        }
    }
    return res;
}

// ---------- fast IO ----------
static char ibuf[1 << 22];
static size_t ipos, ilen;
static inline int gc() {
    if (ipos >= ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static int readInt(long long &out) {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == -1) return 0;
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = v * sign;
    return 1;
}

static char obuf[1 << 22];
static size_t opos = 0;
static inline void writeInt(int v) {
    if (opos + 24 >= sizeof(obuf)) { fwrite(obuf, 1, opos, stdout); opos = 0; }
    char tmp[16];
    int t = 0;
    if (v == 0) tmp[t++] = '0';
    while (v > 0) { tmp[t++] = char('0' + v % 10); v /= 10; }
    while (t) obuf[opos++] = tmp[--t];
    obuf[opos++] = '\n';
}

int main() {
    ipos = 0; ilen = 0;
    long long nn, qq;
    if (!readInt(nn)) return 0;
    readInt(qq);
    n = (int)nn; Q = (int)qq;
    for (int i = 0; i < n; i++) {
        readInt(px[i]);
        readInt(py[i]);
        order[i] = i;
    }
    nodeTot = 1;
    build(0, 0, n);
    for (int q = 0; q < Q; q++) {
        long long z, R;
        readInt(z);
        readInt(R);
        writeInt(query(z, R * R));
    }
    if (opos) fwrite(obuf, 1, opos, stdout);
    return 0;
}
