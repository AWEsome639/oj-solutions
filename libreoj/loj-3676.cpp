/*
 * LOJ #3676 「北大集训 2021」小明的树   （API id = 41713）
 * ---------------------------------------------------------------------------
 * 题意
 *   以 1 为根、n 个点的树；每个非根点有一盏灯；给定 2..n 的排列 a[1..n-1]。
 *   依次点亮 a[1], a[2], ..., a[n-1]；每次点灯后若整棵树"美丽"，计数器加上
 *   此刻"被点亮节点构成的连通块个数"。n-1 次点灯后的计数器值即答案。
 *   美丽：对每个被点亮的节点，其子树内节点全被点亮。
 *   另有 m 次操作：删一条边、加一条边，保证仍是树；每次操作后重新点灯求答案。
 *   范围 n,m <= 5*10^5。
 *
 * =========================== 推导（自己证一遍）===========================
 *
 * 记号：t[v] = v 在排列中的位置（1..n-1）；根无灯，令 t[1] = n（"永远比任何
 *       时刻晚"，即根永远处于未点亮状态）。
 *       时刻 i 表示已点亮 a[1..i]，i ∈ [0, n-1]。
 *       L_i = {v : t[v] <= i}（已点亮），U_i = V \ L_i（未点亮，恒含根 1）。
 *       lo(e) = min(t[x],t[y]), hi(e) = max(t[x],t[y])，e = (x,y)。
 *
 * 引理 1（美丽 <=> 未点亮集连通）
 *   "美丽" 的定义 <=> 不存在 (父亮、子灭) 的边 <=> ∀v∈U_i\{1}, par(v)∈U_i
 *   <=> U_i 是祖先封闭的。因为 1∈U_i 恒成立，祖先封闭 <=> U_i 里每个点到根的
 *   路径都在 U_i 中 <=> U_i（在树上的诱导子图）连通。反过来，U_i 连通且含根
 *   <=> 任取 v∈U_i，根到 v 的路全在 U_i <=> 祖先封闭。证毕。
 *
 * 引理 2（点边转化：森林连通块数 = 点数 - 边数）
 *   设 f(i) = |U_i| - |{e : e 的两端点都属于 U_i}|。
 *   由于整棵树是森林（树），U_i 的诱导子图也是森林，故 f(i) 恰为 U_i 的连通块
 *   个数，恒 >= 1。由引理 1：i 美丽 <=> f(i) = 1。   （f(i)=1 <=> 仅一个连通块）
 *   又 |U_i| = n - i；两端点都未点亮 <=> i < t[x] 且 i < t[y] <=> i < lo(e)。
 *   故   f(i) = (n - i) - #{e : lo(e) > i}.                       ……(1)
 *
 * 引理 3（点亮连通块个数 = 两端异色的边数）
 *   L_i 的每个连通块 C 是树上的连通点集，取其中离根最近的点 r_C，则 par(r_C)
 *   不在 L_i 中（否则 par(r_C) 与 C 连通、更靠近根，矛盾），于是 C 恰好"负责"
 *   边界边 (r_C, par(r_C))；不同块的 r_C 不同。反过来任一条两端异色的边，其中
 *   属于 L_i 的那个端点必是它所在块的 r_C（若它是"下方"端点，说明它的父在 L_i
 *   里、同块，与它是块内离根最近者矛盾）。故
 *       comp(i) = #两端异色的边 = #{e : lo(e) <= i < hi(e)} =: g(i).   ……(2)
 *
 *   （顺带：恒等式 g(i) = comp(i) + f(i) - 1，因为 comp(i)=i-#{hi<=i}。）
 *
 * 定理 答案 = sum_{i : f(i) = 1} g(i)。
 *   由引理 1：i 美丽 <=> f(i)=1，此时由 (2) 有 comp(i)=g(i)，而答案正是
 *   sum_{i 美丽} comp(i)。又 f(n-1) = 1 恒成立，故 min_i f(i) = 1，
 *   "取最小值的位置"与"美丽时刻"完全一致。证毕。
 *
 * 注意 f、g 都只依赖"边集"与每个点的 t 值，与树的定向（父子关系）无关，
 * 因此删边/加边只需对两条边做区间修改，无需 LCT/重链剖分。
 *
 * ============================== 复杂度 ==============================
 *   预处理 O(n)，每次修改 O(log n)，总 O((n+m) log n)，空间 O(n)。
 *   答案上界 n(n-1)/2 ≈ 1.25e11，用 long long。
 * ====================================================================
 */
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 500005;

int n, m;
int tval[MAXN];   // tval[v] = 灯 v 被点亮的时刻；tval[1] = n

/* ---------- 快速读入 ---------- */
static char ibuf[1 << 25];
int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return sgn * x;
}

/* ---------- 线段树 ----------
 * 维护数组 f[0..n-1] 与 g[0..n-1]：
 *   结点存 (mn = 该段 f 的最小值, cnt = 取到该最小值的下标个数,
 *           sg  = 这些下标处 g 值之和)。
 * 两种懒标记：lzF（整段 f 加）、lzG（整段 g 加）。
 * 整段 g 加 d 时，该段最小值不变、个数不变，只有 sg += d * cnt。*/
int mn[4 * MAXN], cntm[4 * MAXN], lzF[4 * MAXN];
long long sg[4 * MAXN], lzG[4 * MAXN];

static inline void pull(int o) {
    int l = o << 1, r = l | 1;
    if (mn[l] < mn[r]) {
        mn[o] = mn[l]; cntm[o] = cntm[l]; sg[o] = sg[l];
    } else if (mn[l] > mn[r]) {
        mn[o] = mn[r]; cntm[o] = cntm[r]; sg[o] = sg[r];
    } else {
        mn[o] = mn[l]; cntm[o] = cntm[l] + cntm[r]; sg[o] = sg[l] + sg[r];
    }
}
static inline void applyF(int o, int d) { mn[o] += d; lzF[o] += d; }
static inline void applyG(int o, long long d) { sg[o] += d * cntm[o]; lzG[o] += d; }
static inline void push(int o) {
    if (lzF[o]) { applyF(o << 1, lzF[o]); applyF(o << 1 | 1, lzF[o]); lzF[o] = 0; }
    if (lzG[o]) { applyG(o << 1, lzG[o]); applyG(o << 1 | 1, lzG[o]); lzG[o] = 0; }
}

void build(int o, int l, int r, const int *fv, const long long *gv) {
    if (l == r) { mn[o] = fv[l]; cntm[o] = 1; sg[o] = gv[l]; return; }
    int mid = (l + r) >> 1;
    build(o << 1, l, mid, fv, gv);
    build(o << 1 | 1, mid + 1, r, fv, gv);
    pull(o);
}
void addF(int o, int l, int r, int ql, int qr, int d) {
    if (ql <= l && r <= qr) { applyF(o, d); return; }
    push(o);
    int mid = (l + r) >> 1;
    if (ql <= mid) addF(o << 1, l, mid, ql, qr, d);
    if (qr > mid) addF(o << 1 | 1, mid + 1, r, ql, qr, d);
    pull(o);
}
void addG(int o, int l, int r, int ql, int qr, long long d) {
    if (ql <= l && r <= qr) { applyG(o, d); return; }
    push(o);
    int mid = (l + r) >> 1;
    if (ql <= mid) addG(o << 1, l, mid, ql, qr, d);
    if (qr > mid) addG(o << 1 | 1, mid + 1, r, ql, qr, d);
    pull(o);
}

/* 边的两条贡献（见 (1)(2)）：
 *   f: -1 on [0, lo-1]   （i < lo 时两端都未点亮）
 *   g: +1 on [lo, hi-1]  （恰有一端被点亮）*/
static inline void edgeAdd(int lo, int hi, int sgn) {
    addF(1, 0, n - 1, 0, lo - 1, -sgn);          // lo >= 1，区间非空
    addG(1, 0, n - 1, lo, hi - 1, 1LL * sgn);    // hi > lo，区间非空
}

int main() {
    n = readInt(); m = readInt();
    static int ex[MAXN], ey[MAXN];
    for (int i = 0; i < n - 1; i++) { ex[i] = readInt(); ey[i] = readInt(); }
    for (int i = 1; i <= n - 1; i++) tval[readInt()] = i;
    tval[1] = n;

    /* 预处理 f、g：差分数组 O(n) */
    static int cntLo[MAXN + 1], difG[MAXN + 2];
    for (int i = 0; i < n - 1; i++) {
        int a = tval[ex[i]], b = tval[ey[i]];
        int lo = a < b ? a : b, hi = a < b ? b : a;
        cntLo[lo]++;
        difG[lo]++; difG[hi]--;
    }
    static int fv[MAXN];
    static long long gv[MAXN];
    // g: 差分前缀和
    {
        int run = 0;
        for (int i = 0; i < n; i++) { run += difG[i]; gv[i] = run; }
    }
    // f(i) = n - i - #{lo > i}
    {
        int greater = 0;               // #{lo(e) > i}，从 i = n-1 往下滚
        for (int i = n - 1; i >= 0; i--) {
            fv[i] = (n - i) - greater;
            greater += cntLo[i];       // 到 i-1 时，lo == i 的也变 > 了
        }
    }

    build(1, 0, n - 1, fv, gv);

    /* 输出答案：min f == 1（恒成立），根结点 sg 即 sum_{f=1} g */
    static char obuf[1 << 22];
    int opos = 0;
    auto writeLL = [&](long long x) {
        char tmp[24]; int k = 0;
        if (x == 0) tmp[k++] = '0';
        while (x > 0) { tmp[k++] = char('0' + x % 10); x /= 10; }
        while (k > 0) {
            if (opos == (int)sizeof(obuf)) { fwrite(obuf, 1, opos, stdout); opos = 0; }
            obuf[opos++] = tmp[--k];
        }
        if (opos == (int)sizeof(obuf)) { fwrite(obuf, 1, opos, stdout); opos = 0; }
        obuf[opos++] = '\n';
    };

    writeLL(sg[1]);                    // 初始树答案
    for (int q = 0; q < m; q++) {
        int x1 = readInt(), y1 = readInt(), x2 = readInt(), y2 = readInt();
        {   // 删除 (x1,y1)：撤销它的贡献
            int a = tval[x1], b = tval[y1];
            edgeAdd(a < b ? a : b, a < b ? b : a, -1);
        }
        {   // 加入 (x2,y2)
            int a = tval[x2], b = tval[y2];
            edgeAdd(a < b ? a : b, a < b ? b : a, +1);
        }
        writeLL(sg[1]);
    }
    fwrite(obuf, 1, opos, stdout);
    return 0;
}
