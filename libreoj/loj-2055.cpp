// loj-2055 「TJOI / HEOI2016」排序
// 题意：1..n 的全排列，做 m 次区间“升序/降序排序”，最后问第 q 位的值。
// 做法：二分答案 X，把排列变成 01 序列 b[i] = (a[i] >= X)。
//       对 01 序列做区间排序 = 统计区间内 1 的个数 c，然后按升降序把 c 个 1
//       贴到区间的一端（区间赋值）。用线段树维护“区间和 + 区间赋值 lazy”。
//       m 次操作后若 b[q] == 1，说明最终值 >= X。
//       二分最大的满足条件的 X 即为答案。
// 复杂度 O((n + m) log n log n)。
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

static const int MAXN = 100005;

int n, m, q;
int a[MAXN];
int op[MAXN], ql[MAXN], qr[MAXN];
int b[MAXN];

int sum[MAXN << 2], lazy[MAXN << 2];  // lazy: -1 无, 0/1 赋值

void build(int node, int l, int r) {
    lazy[node] = -1;
    if (l == r) {
        sum[node] = b[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(node << 1, l, mid);
    build(node << 1 | 1, mid + 1, r);
    sum[node] = sum[node << 1] + sum[node << 1 | 1];
}

void paint(int node, int l, int r, int val) {
    sum[node] = val * (r - l + 1);
    lazy[node] = val;
}

void pushDown(int node, int l, int r) {
    if (lazy[node] != -1) {
        int mid = (l + r) >> 1;
        paint(node << 1, l, mid, lazy[node]);
        paint(node << 1 | 1, mid + 1, r, lazy[node]);
        lazy[node] = -1;
    }
}

void update(int node, int l, int r, int ql_, int qr_, int val) {
    if (ql_ <= l && r <= qr_) {
        paint(node, l, r, val);
        return;
    }
    pushDown(node, l, r);
    int mid = (l + r) >> 1;
    if (ql_ <= mid) update(node << 1, l, mid, ql_, qr_, val);
    if (qr_ > mid) update(node << 1 | 1, mid + 1, r, ql_, qr_, val);
    sum[node] = sum[node << 1] + sum[node << 1 | 1];
}

int querySum(int node, int l, int r, int ql_, int qr_) {
    if (ql_ <= l && r <= qr_) return sum[node];
    pushDown(node, l, r);
    int mid = (l + r) >> 1, res = 0;
    if (ql_ <= mid) res += querySum(node << 1, l, mid, ql_, qr_);
    if (qr_ > mid) res += querySum(node << 1 | 1, mid + 1, r, ql_, qr_);
    return res;
}

// 判定最终第 q 位是否 >= X
bool check(int X) {
    for (int i = 1; i <= n; i++) b[i] = (a[i] >= X) ? 1 : 0;
    build(1, 1, n);
    for (int i = 1; i <= m; i++) {
        int l = ql[i], r = qr[i];
        int c = querySum(1, 1, n, l, r);
        if (c == 0) continue;
        if (op[i] == 0) {  // 升序：1 都在右端
            if (r - c >= l) update(1, 1, n, l, r - c, 0);
            if (c > 0) update(1, 1, n, r - c + 1, r, 1);
        } else {  // 降序：1 都在左端
            if (c > 0) update(1, 1, n, l, l + c - 1, 1);
            if (l + c <= r) update(1, 1, n, l + c, r, 0);
        }
    }
    return querySum(1, 1, n, q, q) == 1;
}

int main() {
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    for (int i = 1; i <= m; i++) scanf("%d %d %d", &op[i], &ql[i], &qr[i]);
    scanf("%d", &q);
    int lo = 1, hi = n, ans = 1;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        if (check(mid)) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    printf("%d\n", ans);
    return 0;
}
