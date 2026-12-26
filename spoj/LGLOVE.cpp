#include <bits/stdc++.h>
using namespace std;
static const int MOD = 1000000007;
static const int INF = 1000000000;
static const int MAXA = 300000;

static int preLCM[MAXA + 1];

struct Val {
    int mn1, mn2, mx;
};

static inline Val mergeVal(const Val& a, const Val& b) {
    int cand[4] = {a.mn1, a.mn2, b.mn1, b.mn2};
    int m1 = INF, m2 = INF;
    for (int i = 0; i < 4; i++) {
        int x = cand[i];
        if (x >= INF) continue;
        if (x < m1) { m2 = m1; m1 = x; }
        else if (x > m1 && x < m2) m2 = x;
    }
    Val r; r.mn1 = m1; r.mn2 = m2; r.mx = a.mx > b.mx ? a.mx : b.mx;
    return r;
}

static vector<int> lazy;
static vector<Val> seg;

static void applyAdd(int idx, int v) {
    seg[idx].mn1 += v;
    if (seg[idx].mn2 < INF) seg[idx].mn2 += v;
    seg[idx].mx += v;
    lazy[idx] += v;
}
static void pushDown(int idx) {
    int z = lazy[idx];
    if (z) { applyAdd(idx << 1, z); applyAdd(idx << 1 | 1, z); lazy[idx] = 0; }
}
static void build(int idx, int l, int r, const vector<int>& a) {
    lazy[idx] = 0;
    if (l == r) {
        seg[idx].mn1 = a[l]; seg[idx].mn2 = INF; seg[idx].mx = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(idx << 1, l, mid, a);
    build(idx << 1 | 1, mid + 1, r, a);
    seg[idx] = mergeVal(seg[idx << 1], seg[idx << 1 | 1]);
}
static void rangeAdd(int idx, int l, int r, int ql, int qr, int v) {
    if (ql <= l && r <= qr) { applyAdd(idx, v); return; }
    pushDown(idx);
    int mid = (l + r) >> 1;
    if (ql <= mid) rangeAdd(idx << 1, l, mid, ql, qr, v);
    if (qr > mid) rangeAdd(idx << 1 | 1, mid + 1, r, ql, qr, v);
    int oldLazy = lazy[idx];
    seg[idx] = mergeVal(seg[idx << 1], seg[idx << 1 | 1]);
    lazy[idx] = 0; (void)oldLazy;
}
static Val rangeQuery(int idx, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return seg[idx];
    pushDown(idx);
    int mid = (l + r) >> 1;
    if (qr <= mid) return rangeQuery(idx << 1, l, mid, ql, qr);
    if (ql > mid) return rangeQuery(idx << 1 | 1, mid + 1, r, ql, qr);
    Val a = rangeQuery(idx << 1, l, mid, ql, qr);
    Val b = rangeQuery(idx << 1 | 1, mid + 1, r, ql, qr);
    return mergeVal(a, b);
}

int main() {
    // smallest prime factor precompute LCM(1..x)
    vector<int> spf(MAXA + 1, 0);
    for (int i = 2; i <= MAXA; i++) if (!spf[i]) for (int j = i; j <= MAXA; j += i) if (!spf[j]) spf[j] = i;
    preLCM[0] = 1;
    for (int x = 1; x <= MAXA; x++) {
        long long v = preLCM[x - 1];
        if (x >= 2) {
            int p = spf[x], y = x;
            while (y % p == 0) y /= p;
            if (y == 1) v = v * p % MOD;
        }
        preLCM[x] = (int)v;
    }
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    lazy.assign(4 * n + 5, 0);
    seg.assign(4 * n + 5, {INF, INF, -INF});
    build(1, 0, n - 1, a);
    for (int qi = 0; qi < m; qi++) {
        int op, i, j;
        scanf("%d %d %d", &op, &i, &j);
        if (op == 0) {
            int p; scanf("%d", &p);
            rangeAdd(1, 0, n - 1, i, j, p);
        } else {
            Val v = rangeQuery(1, 0, n - 1, i, j);
            if (op == 1) {
                if (v.mx == 0) printf("0\n");
                else printf("%d\n", preLCM[v.mx]);
            } else {
                if (v.mn1 == 0) printf("0\n");
                else printf("%d\n", preLCM[v.mn1]);
            }
        }
    }
    return 0;
}
