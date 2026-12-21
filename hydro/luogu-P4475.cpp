#include <bits/stdc++.h>
using namespace std;

// Solution for BZOJ 4475 / Hydro 8502 "Chocolate".
// Half-plane weighted sum: sum of h over points with a*x + b*y < c.
// The input is guaranteed to be generated randomly, so a kd-tree with
// bounding-box pruning gives small constants.
// Coordinates and weights fit in 64-bit: |a*x| <= 1e18, sum <= 2e18.

const int MAXN = 50005;

int n, m;
long long px[MAXN], py[MAXN], ph[MAXN];

int ordArr[MAXN];
int lc[MAXN], rc[MAXN], tl[MAXN], trr[MAXN];
long long mnx[MAXN], mxx[MAXN], mny[MAXN], mxy[MAXN], sumH[MAXN];

int curdim;

bool cmpIdx(int i, int j) {
    if (curdim == 0) {
        if (px[i] != px[j]) return px[i] < px[j];
        return py[i] < py[j];
    }
    if (py[i] != py[j]) return py[i] < py[j];
    return px[i] < px[j];
}

// Build a kd-tree over ordArr[l..r), return the root id of this subtree.
int build(int l, int r) {
    if (l >= r) return 0;
    long long nx = px[ordArr[l]], xx = nx;
    long long ny = py[ordArr[l]], xy = ny;
    for (int i = l + 1; i < r; i++) {
        int id = ordArr[i];
        if (px[id] < nx) nx = px[id];
        if (px[id] > xx) xx = px[id];
        if (py[id] < ny) ny = py[id];
        if (py[id] > xy) xy = py[id];
    }
    curdim = ((xx - nx) >= (xy - ny)) ? 0 : 1;
    int mid = (l + r) >> 1;
    nth_element(ordArr + l, ordArr + mid, ordArr + r, cmpIdx);
    int id = ordArr[mid];
    tl[id] = l;
    trr[id] = r;
    lc[id] = build(l, mid);
    rc[id] = build(mid + 1, r);
    long long a1 = px[id], a2 = px[id], b1 = py[id], b2 = py[id];
    long long s = ph[id];
    int u = lc[id], v = rc[id];
    if (u) {
        if (mnx[u] < a1) a1 = mnx[u];
        if (mxx[u] > a2) a2 = mxx[u];
        if (mny[u] < b1) b1 = mny[u];
        if (mxy[u] > b2) b2 = mxy[u];
        s += sumH[u];
    }
    if (v) {
        if (mnx[v] < a1) a1 = mnx[v];
        if (mxx[v] > a2) a2 = mxx[v];
        if (mny[v] < b1) b1 = mny[v];
        if (mxy[v] > b2) b2 = mxy[v];
        s += sumH[v];
    }
    mnx[id] = a1;
    mxx[id] = a2;
    mny[id] = b1;
    mxy[id] = b2;
    sumH[id] = s;
    return id;
}

long long answer;

void query(int id, long long a, long long b, long long c) {
    if (id == 0) return;
    long long vx0 = (a >= 0) ? mnx[id] : mxx[id];
    long long vx1 = (a >= 0) ? mxx[id] : mnx[id];
    long long vy0 = (b >= 0) ? mny[id] : mxy[id];
    long long vy1 = (b >= 0) ? mxy[id] : mny[id];
    long long vmin = a * vx0 + b * vy0;
    long long vmax = a * vx1 + b * vy1;
    if (vmax < c) {
        answer += sumH[id];
        return;
    }
    if (vmin >= c) return;
    if (trr[id] - tl[id] <= 16) {
        for (int i = tl[id]; i < trr[id]; i++) {
            int p = ordArr[i];
            if (a * px[p] + b * py[p] < c) answer += ph[p];
        }
        return;
    }
    if (a * px[id] + b * py[id] < c) answer += ph[id];
    query(lc[id], a, b, c);
    query(rc[id], a, b, c);
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) {
        long long x, y, h;
        scanf("%lld %lld %lld", &x, &y, &h);
        px[i] = x;
        py[i] = y;
        ph[i] = h;
        ordArr[i] = i;
    }
    int root = build(1, n + 1);
    for (int i = 0; i < m; i++) {
        long long a, b, c;
        scanf("%lld %lld %lld", &a, &b, &c);
        answer = 0;
        query(root, a, b, c);
        printf("%lld\n", answer);
    }
    return 0;
}
