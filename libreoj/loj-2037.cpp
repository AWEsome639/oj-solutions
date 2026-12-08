// LOJ 2037 「SHOI2015」脑洞治疗仪
// 线段树: 区间赋值 + 区间最大连续 0 + "把区间内前 f 个 0 变成 1"
#include <cstdio>
#include <algorithm>
using namespace std;

static const int MAXN = 200005;
int n, m;
int ones[MAXN << 2];      // 1 的个数
int lz[MAXN << 2], rz[MAXN << 2], mz[MAXN << 2];  // 前缀/后缀/最大连续 0
int tag[MAXN << 2];       // -1 无, 0 全 0, 1 全 1
int lenOf[MAXN << 2];

inline void build(int x, int l, int r) {
    lenOf[x] = r - l + 1;
    ones[x] = lenOf[x];       // 初始全 1
    lz[x] = rz[x] = mz[x] = 0;
    tag[x] = -1;
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(x << 1, l, mid);
    build(x << 1 | 1, mid + 1, r);
}

inline void setVal(int x, int v) {
    tag[x] = v;
    if (v == 1) {
        ones[x] = lenOf[x]; lz[x] = rz[x] = mz[x] = 0;
    } else {
        ones[x] = 0; lz[x] = rz[x] = mz[x] = lenOf[x];
    }
}

inline void pushDown(int x) {
    if (tag[x] != -1) {
        setVal(x << 1, tag[x]);
        setVal(x << 1 | 1, tag[x]);
        tag[x] = -1;
    }
}

inline void pull(int x) {
    int L = x << 1, R = L | 1;
    ones[x] = ones[L] + ones[R];
    mz[x] = max(max(mz[L], mz[R]), rz[L] + lz[R]);
    lz[x] = (lz[L] == lenOf[L]) ? lenOf[L] + lz[R] : lz[L];
    rz[x] = (rz[R] == lenOf[R]) ? lenOf[R] + rz[L] : rz[R];
}

void assign_(int x, int l, int r, int ql, int qr, int v) {
    if (ql <= l && r <= qr) { setVal(x, v); return; }
    pushDown(x);
    int mid = (l + r) >> 1;
    if (ql <= mid) assign_(x << 1, l, mid, ql, qr, v);
    if (qr > mid) assign_(x << 1 | 1, mid + 1, r, ql, qr, v);
    pull(x);
}

int queryOnes(int x, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return ones[x];
    pushDown(x);
    int mid = (l + r) >> 1, res = 0;
    if (ql <= mid) res += queryOnes(x << 1, l, mid, ql, qr);
    if (qr > mid) res += queryOnes(x << 1 | 1, mid + 1, r, ql, qr);
    return res;
}

struct Res {
    int len, lz, rz, mz;
};
Res queryZero(int x, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return Res{lenOf[x], lz[x], rz[x], mz[x]};
    pushDown(x);
    int mid = (l + r) >> 1;
    if (qr <= mid) return queryZero(x << 1, l, mid, ql, qr);
    if (ql > mid) return queryZero(x << 1 | 1, mid + 1, r, ql, qr);
    Res a = queryZero(x << 1, l, mid, ql, qr);
    Res b = queryZero(x << 1 | 1, mid + 1, r, ql, qr);
    Res c;
    c.len = a.len + b.len;
    c.mz = max(max(a.mz, b.mz), a.rz + b.lz);
    c.lz = (a.lz == a.len) ? a.len + b.lz : a.lz;
    c.rz = (b.rz == b.len) ? b.len + a.rz : b.rz;
    return c;
}

// 把 [ql,qr] 内最靠前的 f 个 0 变成 1
void fillZeros(int x, int l, int r, int ql, int qr, int &f) {
    if (f <= 0 || qr < l || r < ql) return;
    int zeros = lenOf[x] - ones[x];
    if (zeros == 0) return;
    if (ql <= l && r <= qr && zeros <= f) {
        f -= zeros;
        setVal(x, 1);
        return;
    }
    if (l == r) {
        f--;
        setVal(x, 1);
        return;
    }
    pushDown(x);
    int mid = (l + r) >> 1;
    fillZeros(x << 1, l, mid, ql, qr, f);
    fillZeros(x << 1 | 1, mid + 1, r, ql, qr, f);
    pull(x);
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    build(1, 1, n);
    for (int i = 0; i < m; i++) {
        int op;
        scanf("%d", &op);
        if (op == 0) {
            int l, r; scanf("%d %d", &l, &r);
            assign_(1, 1, n, l, r, 0);
        } else if (op == 1) {
            int l0, r0, l1, r1;
            scanf("%d %d %d %d", &l0, &r0, &l1, &r1);
            int c = queryOnes(1, 1, n, l0, r0);
            assign_(1, 1, n, l0, r0, 0);
            if (c > 0) fillZeros(1, 1, n, l1, r1, c);
        } else {
            int l, r; scanf("%d %d", &l, &r);
            Res res = queryZero(1, 1, n, l, r);
            printf("%d\n", res.mz);
        }
    }
    return 0;
}
