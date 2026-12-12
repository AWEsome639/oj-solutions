#include <bits/stdc++.h>
using namespace std;

static const int MAXNODE = 1400000;
struct Node { int mx, tag; };
static Node T[MAXNODE];
static int QX0, QX1, QY0, QY1, QV;

static inline void push(int node) {
    int t = T[node].tag;
    if (!t) return;
    int b = node << 2;
    T[b + 1].tag = t; T[b + 1].mx = t;
    T[b + 2].tag = t; T[b + 2].mx = t;
    T[b + 3].tag = t; T[b + 3].mx = t;
    T[b + 4].tag = t; T[b + 4].mx = t;
    T[node].tag = 0;
}

static void update(int node, int x0, int y0, int sz) {
    if (QX0 <= x0 && x0 + sz <= QX1 && QY0 <= y0 && y0 + sz <= QY1) {
        T[node].tag = QV;
        T[node].mx = QV;
        return;
    }
    push(node);
    int h = sz >> 1;
    int base = node << 2;
    int xm = x0 + h, ym = y0 + h;
    if (QX0 < xm && QX1 > x0) {
        if (QY0 < ym && QY1 > y0) update(base + 1, x0, y0, h);
        if (QY0 < y0 + sz && QY1 > ym) update(base + 3, x0, ym, h);
    }
    if (QX0 < x0 + sz && QX1 > xm) {
        if (QY0 < ym && QY1 > y0) update(base + 2, xm, y0, h);
        if (QY0 < y0 + sz && QY1 > ym) update(base + 4, xm, ym, h);
    }
    int a = T[base + 1].mx, b;
    b = T[base + 2].mx; if (b > a) a = b;
    b = T[base + 3].mx; if (b > a) a = b;
    b = T[base + 4].mx; if (b > a) a = b;
    T[node].mx = a;
}

static int query(int node, int x0, int y0, int sz) {
    if (QX0 <= x0 && x0 + sz <= QX1 && QY0 <= y0 && y0 + sz <= QY1) return T[node].mx;
    int t = T[node].tag;
    if (t) return t;
    int h = sz >> 1;
    int base = node << 2;
    int xm = x0 + h, ym = y0 + h;
    int res = 0, r;
    if (QX0 < xm && QX1 > x0) {
        if (QY0 < ym && QY1 > y0) { r = query(base + 1, x0, y0, h); if (r > res) res = r; }
        if (QY0 < y0 + sz && QY1 > ym) { r = query(base + 3, x0, ym, h); if (r > res) res = r; }
    }
    if (QX0 < x0 + sz && QX1 > xm) {
        if (QY0 < ym && QY1 > y0) { r = query(base + 2, xm, y0, h); if (r > res) res = r; }
        if (QY0 < y0 + sz && QY1 > ym) { r = query(base + 4, xm, ym, h); if (r > res) res = r; }
    }
    return res;
}

int main() {
    int D, S, N;
    if (scanf("%d%d%d", &D, &S, &N) != 3) return 0;
    int P = 1;
    while (P < D || P < S) P <<= 1;
    int nodes = 1;
    for (int s = 1; s < P; s <<= 1) nodes = nodes * 4 + 1;
    for (int i = 0; i < nodes; ++i) { T[i].mx = 0; T[i].tag = 0; }
    int ans = 0;
    for (int i = 0; i < N; ++i) {
        int d, s, w, x, y;
        if (scanf("%d%d%d%d%d", &d, &s, &w, &x, &y) != 5) break;
        QX0 = x; QX1 = x + d; QY0 = y; QY1 = y + s;
        int h = query(0, 0, 0, P);
        QV = h + w;
        update(0, 0, 0, P);
        if (QV > ans) ans = QV;
    }
    printf("%d\n", ans);
    return 0;
}
