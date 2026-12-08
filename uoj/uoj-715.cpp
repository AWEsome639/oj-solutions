// UOJ #715 【北大集训2021】小明的树
//
// 推导(全部只依赖"无向边集",不需要定根,也不需要 LCT):
//  令 w(v) = v 的点亮时刻(pos), 对根 1 取 w(1) = n+1 (根永不点灯).
//  B(t) = 时刻 t 已点亮节点的连通块数, 美丽(t) <=> 已点亮集合对后代封闭.
//  记 S_t = 未点亮集合 = {a_{t+1..n-1}} ∪ {1},  则
//     美丽(t) <=> S_t 连通          (树中唯一路径必经: 若 v 亮而子树里有不亮的 u,
//                                    则 1 与 u 被 v 隔断)
//  对森林: c(S) = |S| - e(S), 于是
//     D(t) := c(S_t) - 1 = (n-1-t) - #{e : min(w) > t}  >= 0,
//     美丽(t) <=> D(t) = 0.
//  又 Span(t) := 横跨 (L_t, S_t) 的边数 = #{e : min(w) <= t < max(w)},
//     而 B(t) = Span(t) - c(S_t) + 1  =>  美丽时 B(t) = Span(t).
//  故 答案 = sum_{t: D(t)=0} Span(t).
//
//  每条边 (u,v) 只做两次区间加: Span += 1 于 [lo, hi-1]; D -= 1 于 [1, lo-1].
//  线段树维护 (min D, 取到 min 的位置上 Span 之和). 一次修改 = 删一条边 + 加一条边
//  = O(log n) 区间加.  D(n-1)=0 恒成立, 故最小值必为 0.
#include <cstdio>

static const int MAXN = 500005;
static int n, m, N;

/* ---------------- fast IO ---------------- */
namespace IO {
static const int SZ = 1 << 20;
static char ib[SZ];
static int ilen = 0, ipos = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ib, 1, SZ, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ib[ipos++];
}
static int readInt() {
    int c;
    do {
        c = gc();
        if (c < 0) return -1;
    } while (c < '0' || c > '9');
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}
static char ob[1 << 22];
static int olen = 0;
static inline void flush() {
    if (olen) fwrite(ob, 1, olen, stdout), olen = 0;
}
static inline void writeLL(long long x) {
    if (olen > (1 << 21)) flush();
    char tmp[24];
    int t = 0;
    if (x == 0) tmp[t++] = '0';
    while (x > 0) {
        tmp[t++] = char('0' + (int)(x % 10));
        x /= 10;
    }
    while (t) ob[olen++] = tmp[--t];
    ob[olen++] = '\n';
}
}  // namespace IO

/* ---------------- segment tree over t = 1..N ---------------- */
static int mn[4 * MAXN], cntm[4 * MAXN], lzD[4 * MAXN], lzG[4 * MAXN];
static long long sg[4 * MAXN];

static inline void applyD(int o, int v) {
    mn[o] += v;
    lzD[o] += v;
}
static inline void applyG(int o, int v) {
    sg[o] += (long long)v * cntm[o];
    lzG[o] += v;
}
static inline void pushDownST(int o) {
    if (lzD[o]) {
        applyD(o << 1, lzD[o]);
        applyD(o << 1 | 1, lzD[o]);
        lzD[o] = 0;
    }
    if (lzG[o]) {
        applyG(o << 1, lzG[o]);
        applyG(o << 1 | 1, lzG[o]);
        lzG[o] = 0;
    }
}
static inline void pullST(int o) {
    int l = o << 1, r = l | 1;
    if (mn[l] < mn[r]) {
        mn[o] = mn[l];
        cntm[o] = cntm[l];
        sg[o] = sg[l];
    } else if (mn[r] < mn[l]) {
        mn[o] = mn[r];
        cntm[o] = cntm[r];
        sg[o] = sg[r];
    } else {
        mn[o] = mn[l];
        cntm[o] = cntm[l] + cntm[r];
        sg[o] = sg[l] + sg[r];
    }
}
static void build(int o, int l, int r, const int* dv, const int* sv) {
    if (l == r) {
        mn[o] = dv[l];
        cntm[o] = 1;
        sg[o] = sv[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(o << 1, l, mid, dv, sv);
    build(o << 1 | 1, mid + 1, r, dv, sv);
    pullST(o);
}
static void updD(int o, int l, int r, int ql, int qr, int v) {
    if (ql > qr) return;
    if (ql <= l && r <= qr) {
        applyD(o, v);
        return;
    }
    pushDownST(o);
    int mid = (l + r) >> 1;
    if (ql <= mid) updD(o << 1, l, mid, ql, qr, v);
    if (qr > mid) updD(o << 1 | 1, mid + 1, r, ql, qr, v);
    pullST(o);
}
static void updS(int o, int l, int r, int ql, int qr, int v) {
    if (ql > qr) return;
    if (ql <= l && r <= qr) {
        applyG(o, v);
        return;
    }
    pushDownST(o);
    int mid = (l + r) >> 1;
    if (ql <= mid) updS(o << 1, l, mid, ql, qr, v);
    if (qr > mid) updS(o << 1 | 1, mid + 1, r, ql, qr, v);
    pullST(o);
}

/* 一条无向边 (u,v) 的两个区间贡献; delta=+1 加入, -1 删除 */
static int wv[MAXN];
static inline int imin(int a, int b) { return a < b ? a : b; }
static inline int imax(int a, int b) { return a > b ? a : b; }
static void edgeAdd(int u, int v, int delta) {
    int a = wv[u], b = wv[v];
    int lo = imin(a, b), hi = imax(a, b);
    // Span: +delta on [lo, hi-1]
    updS(1, 1, N, lo, hi - 1, delta);
    // D: -delta on [1, lo-1]
    updD(1, 1, N, 1, lo - 1, -delta);
}

int main() {
    n = IO::readInt();
    m = IO::readInt();
    if (n < 2) return 0;
    N = n - 1;

    static int eu[MAXN], ev[MAXN];
    for (int i = 1; i < n; ++i) {
        eu[i] = IO::readInt();
        ev[i] = IO::readInt();
    }
    // permutation -> glowing time; node 1 gets n+1 = N+2 (never lit)
    for (int i = 1; i <= N; ++i) {
        int a = IO::readInt();
        wv[a] = i;
    }
    wv[1] = N + 2;

    // difference arrays for the initial tree
    static int dS[MAXN + 3], dD[MAXN + 3];
    for (int i = 0; i <= N + 2; ++i) dS[i] = dD[i] = 0;
    for (int i = 1; i < n; ++i) {
        int a = wv[eu[i]], b = wv[ev[i]];
        int lo = imin(a, b), hi = imax(a, b);
        // Span range [lo, hi-1]
        if (lo <= N && lo <= hi - 1) {
            int R = imin(hi - 1, N);
            ++dS[lo];
            --dS[R + 1];
        }
        // D range [1, lo-1]
        if (lo >= 2) {
            int R = imin(lo - 1, N);
            --dD[1];
            ++dD[R + 1];
        }
    }
    static int dv[MAXN + 3], sv[MAXN + 3];
    int runS = 0, runD = 0;
    for (int t = 1; t <= N; ++t) {
        runS += dS[t];
        runD += dD[t];
        dv[t] = (N - t) + runD;  // D(t) = (n-1-t) - #{lo > t}
        sv[t] = runS;            // Span(t)
    }
    build(1, 1, N, dv, sv);
    IO::writeLL(sg[1]);

    for (int qi = 0; qi < m; ++qi) {
        int x1 = IO::readInt(), y1 = IO::readInt();
        int x2 = IO::readInt(), y2 = IO::readInt();
        edgeAdd(x1, y1, -1);
        edgeAdd(x2, y2, +1);
        IO::writeLL(sg[1]);
    }
    IO::flush();
    return 0;
}
