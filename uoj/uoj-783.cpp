/*
 * UOJ #783  新年的双区间操作
 *
 * 模型（见 uoj-783.md）：初始序列 a[1..n]；m 个固定操作，第 i 个为
 *   if (max a[l_i..r_i] >= x_i)  then  a[j] = max(a[j], y_i)  for j in [l_i', r_i']
 * 然后是 q 次"累积"的点修改（改的是初始序列的某个位置 a_p := v），
 * 每次修改后输出"顺序执行完 m 个操作后整个序列的最大值"。
 *
 * 本文件：按定义逐操作模拟。段树维护区间 max + 区间 chmax 惰性标记
 *   （chmax 是"对整段取 max"，故 node.mx = max(node.mx, y)、tag = max(tag, y)
 *    只在被完整覆盖时打标记即可，不需要 Segment Tree Beats）。
 * 复杂度：每次修改 O(m log n)，总计 O(q*m*log n)。
 *
 * 覆盖的子任务（据题面表格）：#1 (n,m<=100, q<=500)、#2 (n<=1e5, m<=1000, q<=500)。
 * 对 #3~#7（q 到 6e5）会超时 —— 本文件不是满分提交解，见 md 的诚实结论。
 */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <algorithm>
using namespace std;

static const int MAXN = 200000;
static const int NEG = INT_MIN;          /* 惰性标记的空值 */

static int n, m, q;
static int a[MAXN + 5];
static int L[MAXN + 5], R[MAXN + 5], X[MAXN + 5];
static int LP[MAXN + 5], RP[MAXN + 5], Y[MAXN + 5];

static int mx[MAXN * 4 + 5];
static int tag_[MAXN * 4 + 5];

static void build(int v, int l, int r) {
    tag_[v] = NEG;
    if (l == r) { mx[v] = a[l]; return; }
    int mid = (l + r) >> 1;
    build(v << 1, l, mid);
    build(v << 1 | 1, mid + 1, r);
    mx[v] = max(mx[v << 1], mx[v << 1 | 1]);
}

static inline void apply_chmax(int v, int y) {
    if (y > mx[v]) mx[v] = y;
    if (y > tag_[v]) tag_[v] = y;
}

static inline void push(int v) {
    if (tag_[v] != NEG) {
        apply_chmax(v << 1, tag_[v]);
        apply_chmax(v << 1 | 1, tag_[v]);
        tag_[v] = NEG;
    }
}

/* 对 [ql,qr] 做一个 a[j] = max(a[j], y) */
static void chmax_range(int v, int l, int r, int ql, int qr, int y) {
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) { apply_chmax(v, y); return; }
    push(v);
    int mid = (l + r) >> 1;
    if (ql <= mid) chmax_range(v << 1, l, mid, ql, qr, y);
    if (qr > mid)  chmax_range(v << 1 | 1, mid + 1, r, ql, qr, y);
    mx[v] = max(mx[v << 1], mx[v << 1 | 1]);
}

static int query_max(int v, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return NEG;
    if (ql <= l && r <= qr) return mx[v];
    push(v);
    int mid = (l + r) >> 1;
    int res = NEG;
    if (ql <= mid) res = query_max(v << 1, l, mid, ql, qr);
    if (qr > mid)  res = max(res, query_max(v << 1 | 1, mid + 1, r, ql, qr));
    return res;
}

int main(void) {
    if (scanf("%d %d %d", &n, &m, &q) != 3) return 0;
    if (n < 1 || n > MAXN || m < 1 || m > MAXN || q < 1 || q > 600000) {
        fprintf(stderr, "constraint violated: n=%d m=%d q=%d\n", n, m, q);
        abort();
    }
    for (int i = 1; i <= n; i++) {
        if (scanf("%d", &a[i]) != 1) { fprintf(stderr, "bad a\n"); abort(); }
        if (a[i] < -1000000000 || a[i] > 1000000000) { fprintf(stderr, "a out of range\n"); abort(); }
    }
    for (int i = 1; i <= m; i++) {
        if (scanf("%d %d %d %d %d %d", &L[i], &R[i], &X[i], &LP[i], &RP[i], &Y[i]) != 6) {
            fprintf(stderr, "bad op\n"); abort();
        }
        if (L[i] < 1 || L[i] > R[i] || R[i] > n ||
            LP[i] < 1 || LP[i] > RP[i] || RP[i] > n) { fprintf(stderr, "bad range\n"); abort(); }
    }
    static char obuf[1 << 22];
    int opos = 0;
    build(1, 1, n);
    for (int k = 1; k <= q; k++) {
        int p, v;
        if (scanf("%d %d", &p, &v) != 2) { fprintf(stderr, "bad query\n"); abort(); }
        if (p < 1 || p > n) { fprintf(stderr, "bad p\n"); abort(); }
        if (v < -1000000000 || v > 1000000000) { fprintf(stderr, "v out of range\n"); abort(); }
        /* 累积修改初始序列 */
        a[p] = v;
        build(1, 1, n);
        for (int i = 1; i <= m; i++) {
            int cur = query_max(1, 1, n, L[i], R[i]);
            if (cur >= X[i]) chmax_range(1, 1, n, LP[i], RP[i], Y[i]);
        }
        int ans = query_max(1, 1, n, 1, n);
        opos += sprintf(obuf + opos, "%d\n", ans);
        if (opos > (1 << 22) - 64) { fwrite(obuf, 1, opos, stdout); opos = 0; }
    }
    if (opos) fwrite(obuf, 1, opos, stdout);
    return 0;
}
