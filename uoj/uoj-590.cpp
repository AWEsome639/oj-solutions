// UOJ #590 新年的饮食方案
// 题意：n 个物品，每个有 [a_i,b_i]，每天最多吃 m 个；物品只能在 >= a_i 的天吃，
//       在 c_i 天吃且 c_i>b_i 时产生 c_i-b_i 沮丧值。最小化最大沮丧值。
// 做法：二分答案 D 的可行性由 Hall 条件（区间型）给出：
//   对任意天区间 [L,R]，window 完全落在其中的物品数 <= m(R-L+1)。
//   取 R=k+D 得 D >= (cnt(L,k)-m(k-L+1))/m，故
//   ans = max_{L in {a}, k in {b}, L<=k} ceil((cnt(L,k)-m(k-L+1))/m)
//   其中 cnt(L,k)=#{i: a_i>=L, b_i<=k}。
//   按 b 升序扫描 k：把 b_i=k 的物品对 L<=a_i 的前缀各 +1，查询 L<=k 的前缀最大值，
//   值 = m*L + cnt，线段树维护前缀加 + 前缀最大值，总 O(n log n)。
#include <cstdio>
#include <cstdlib>
#include <algorithm>

static const int MAXN = 1000005;

static int n, m, us;
static int ua[MAXN];
static unsigned long long pk[MAXN];   // (b<<32) | a
static long long seg[MAXN << 2];
static int lz[MAXN << 2];

/* ---------- fast input ---------- */
static char ibuf[1 << 16];
static int blen_ = 0, bpos_ = 0;
static inline int gc() {
    if (bpos_ == blen_) {
        blen_ = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        bpos_ = 0;
        if (blen_ <= 0) return -1;
    }
    return (unsigned char)ibuf[bpos_++];
}
static int rdint() {
    int c = gc();
    while (c < '0' || c > '9') {
        if (c == -1) return -1;
        c = gc();
    }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

/* ---------- segment tree : prefix add(+1) / prefix max ---------- */
static void build(int o, int l, int r) {
    if (l == r) { seg[o] = (long long)m * ua[l]; return; }
    int mid = (l + r) >> 1;
    build(o << 1, l, mid);
    build(o << 1 | 1, mid + 1, r);
    seg[o] = seg[o << 1] > seg[o << 1 | 1] ? seg[o << 1] : seg[o << 1 | 1];
}
static inline void push(int o) {
    if (lz[o]) {
        long long v = lz[o];
        seg[o << 1] += v; lz[o << 1] += (int)v;
        seg[o << 1 | 1] += v; lz[o << 1 | 1] += (int)v;
        lz[o] = 0;
    }
}
static void upd(int o, int l, int r, int q) {   // add 1 on [0..q]
    if (r <= q) { seg[o] += 1; lz[o] += 1; return; }
    push(o);
    int mid = (l + r) >> 1;
    upd(o << 1, l, mid, q);
    if (q > mid) upd(o << 1 | 1, mid + 1, r, q);
    seg[o] = seg[o << 1] > seg[o << 1 | 1] ? seg[o << 1] : seg[o << 1 | 1];
}
static long long qry(int o, int l, int r, int q) {  // max on [0..q]
    if (r <= q) return seg[o];
    push(o);
    int mid = (l + r) >> 1;
    long long res = qry(o << 1, l, mid, q);
    if (q > mid) {
        long long t = qry(o << 1 | 1, mid + 1, r, q);
        if (t > res) res = t;
    }
    return res;
}

int main() {
    n = rdint();
    m = rdint();
    if (n <= 0) { printf("0\n"); return 0; }
    for (int i = 0; i < n; i++) {
        int a = rdint(), b = rdint();
        ua[i] = a;
        pk[i] = ((unsigned long long)(unsigned)b << 32) | (unsigned)a;
    }
    /* compress a */
    std::sort(ua, ua + n);
    us = 0;
    for (int i = 0; i < n; i++)
        if (i == 0 || ua[i] != ua[i - 1]) ua[us++] = ua[i];
    /* sort items by b (then a) */
    std::sort(pk, pk + n);

    build(1, 0, us - 1);

    long long ans = 0;
    int i = 0;
    while (i < n) {
        unsigned long long kk = pk[i] >> 32;
        int k = (int)kk;
        while (i < n && (pk[i] >> 32) == kk) {
            int a = (int)(pk[i] & 0xffffffffu);
            int p = (int)(std::upper_bound(ua, ua + us, a) - ua) - 1;
            upd(1, 0, us - 1, p);
            i++;
        }
        int q = (int)(std::upper_bound(ua, ua + us, k) - ua) - 1;
        if (q >= 0) {
            long long mx = qry(1, 0, us - 1, q);
            long long F = mx - (long long)m * ((long long)k + 1);
            if (F > 0) {
                long long cand = (F + (long long)m - 1) / (long long)m;
                if (cand > ans) ans = cand;
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
