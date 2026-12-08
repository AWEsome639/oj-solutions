// LibreOJ #6730 边双连通生成子图计数   （n <= 18，模数 998244353，C++14）
//
// ── 1. 把"连通无桥"化成"桥容斥 + 商树"（本文件作者自己推的推导）──────────────
// 记 g(S) = G[S] 的连通生成子图个数（g(∅)=0）。目标 b(V) = 连通且无桥的生成子图数。
// 对连通子图 H，令 B(H) 为桥集，二项式定理给出 Σ_{F⊆B(H)} (-1)^{|F|} = [B(H)=∅]，于是
//     b(V) = Σ_{H 连通} Σ_{F⊆B(H)} (-1)^{|F|}.
// 固定 (H,F)，|F|=k：删去 F 后 H 恰裂成 k+1 个连通块，得到 V 的划分 π；F 的每条边连两个
// 不同的块，且 F 在 π 上连通无环 ⇒ F 在 π 上构成一棵"商树"（k = |π|-1）。
// 反过来，给定
//     (划分 π，π 上的一棵生成树 τ，τ 每条边选一条 G 中真正连接这两块的边，每块内部一个连通子图)
// 可唯一还原 (H,F)：H = 各块内部子图 + 那些树边；删去树边正好把 H 断开 ⇒ F 全是桥。
// 树边之间各自独立选边，故
//     b(V) = Σ_{π} (-1)^{|π|-1} (Π_{P∈π} g(P)) · Tree(π),   Tree(π)=Σ_{τ} Π_{(P,Q)∈τ} e(P,Q),
// e(P,Q) = G 中 P、Q 之间的边数。（边集决定一切，不会重复计数。）
//
// ── 2. 按"树边记账端点"扫描，把 Tree(π) 拆成逐点转移 ──────────────────────
// 定义 f_i(S)（i=0..n，S⊆V）为：把 S 划成若干块、块间给一棵生成树 τ、τ 的每条边用 G 的一条
// 真实边实现，并把这条树边"记账"在所实现的那条 G 边的较大端点 u 上，要求所有记账端点 < i；
// 每项权重 (-1)^{|π|-1} Π g(P)。
//   · f_0(S) = g(S)（一条树边都不许 ⇒ 只能一整块）；
//   · 设 u = i-1。若 u ∉ S，没有边能记在 u 上 ⇒ f_i(S) = f_{i-1}(S)；
//   · 若 u ∈ S：看 u 所在的块。所有记在 u 上的树边都过 u 点，删掉它们把 τ 裂成
//     "含该块的那棵子树"+ 若干其它子树。任一其它子树 Q 只由一条记在 u 上的边连到根侧
//     （两条就会在 τ 里成环），其内部记账端点全都 < u，故它自身恰是一个 f_{i-1}(Q) 结构；
//     连接方式有 E(u,Q)=#{(u,v): v∈Q, v<u, uv∈G} 种，并且多出一个非根块要乘 -1。
//     于是（子集卷积意义下）
//         f_i(S) = Σ_{S 的划分} [含 u 的块权重 f_{i-1}] · Π_{其它块 Q} (-f_{i-1}(Q)·E(u,Q))
//                = Exp(a)[S],  a[T]=f_{i-1}(T) (u∈T)，a[T]=-f_{i-1}(T)·E(u,T) (u∉T)。
// 唯一性：给定结构，"删掉记在 u 上的边"是唯一分解；符号自洽：k 个非根子树给 k 个 -1，
// 加各子树内部的 (-1) 恰好凑成 (-1)^{|π|-1}（对 |π| 归纳）。最后 f_n(V) 允许所有记账端点，
// 正是 (1) 的 b(V)。（顺带：各层处理顺序其实任意，只影响分解的嵌套次序，不影响结果。）
//
// 连通数 g：g_all(S)=2^{e(S)} = Σ_{π} Π g(P)，用"含最小位那块"的容斥反解：
//     g(S) = g_all(S) - Σ_{T⊊S, min(S)∈T} g(T)·g_all(S\T).
//
// 实现：集合幂级数 Exp 用"按最高位倍增 + 子集卷积(ranked zeta)"，单次 O(2^m m^2)；
// 共 n 次，总复杂度 O(2^n·n^3)，n=18 约 1.5e9 次基本运算，空间 O(2^n·n)。

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MOD = 998244353;
static const int MAXN = 18;
static const int MAXS = 1 << MAXN;   // 整集数组规模
static const int MAXH = 1 << 17;     // 子集卷积工作区：倍增 Exp 的最大一步只有 n-1 位

int n, m;
int lowAdj[MAXN];   // 比自己编号小的邻居（记账端点这一侧）
int allAdj[MAXN];

static int pc[MAXS];
static int eIn[MAXS];      // 诱导子图内部边数
static int pw2[210];
static int gAll[MAXS];     // 2^{e(S)}
static int con[MAXS];      // g(S)
static int fcur[MAXS];     // f_i
static int arr[MAXS];      // 该层的 Exp 参数 a
static int res[MAXS];      // 该层 Exp 结果

static int FA[MAXN + 1][MAXH], FB[MAXN + 1][MAXH], FC[MAXN + 1][MAXH];
static int bp[MAXH], bq[MAXH];
static unsigned long long ACC[MAXH];

static void zetaF(int *a, int len) {
    for (int step = 1; step < len; step <<= 1)
        for (int base = 0; base < len; base += step << 1)
            for (int k = 0; k < step; k++) {
                int x = a[base + step + k] + a[base + k];
                if (x >= MOD) x -= MOD;
                a[base + step + k] = x;
            }
}
static void zetaI(int *a, int len) {
    for (int step = 1; step < len; step <<= 1)
        for (int base = 0; base < len; base += step << 1)
            for (int k = 0; k < step; k++) {
                int x = a[base + step + k] - a[base + k];
                if (x < 0) x += MOD;
                a[base + step + k] = x;
            }
}

// 子集卷积 c = a * b（不相交并卷积），sz 位。允许 c 与 a、b 重叠。
static void subconv(int sz, const int *a, const int *b, int *c) {
    int len = 1 << sz;
    for (int i = 0; i <= sz; i++) {
        int *fa = FA[i], *fb = FB[i];
        for (int s = 0; s < len; s++) {
            if (pc[s] == i) { fa[s] = a[s]; fb[s] = b[s]; }
            else { fa[s] = 0; fb[s] = 0; }
        }
        zetaF(fa, len);
        zetaF(fb, len);
    }
    for (int i = 0; i <= sz; i++) {
        int *fc = FC[i];
        // 这里 sz <= n-1 <= 17 ⇒ 每格最多累加 sz+1 <= 18 项 (MOD-1)^2 ≈ 1.79e19 < 2^64，
        // 用 64 位无符号累加器一次性收完，不会溢出（n<=18 是题目给定的硬上界）。
        for (int j = 0; j <= i; j++) {
            const int *fa = FA[j], *fb = FB[i - j];
            for (int s = 0; s < len; s++)
                ACC[s] += (unsigned long long)fa[s] * (unsigned long long)fb[s];
        }
        for (int s = 0; s < len; s++) { fc[s] = (int)(ACC[s] % MOD); ACC[s] = 0; }
    }
    for (int i = 0; i <= sz; i++) zetaI(FC[i], len);
    for (int s = 0; s < len; s++) c[s] = FC[pc[s]][s];
}

// b = Exp(a)（集合幂级数指数），按最高位倍增
static void subexp(int sz, const int *a, int *b) {
    b[0] = 1;
    for (int i = 0; i < sz; i++) {
        int t = 1 << i;
        for (int j = 0; j < t; j++) { bp[j] = b[j]; bq[j] = a[j | t]; }
        subconv(i, bp, bq, bp);
        for (int j = 0; j < t; j++) b[j | t] = bp[j];
    }
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        --u; --v;
        allAdj[u] |= 1 << v;
        allAdj[v] |= 1 << u;
        if (u > v) { int t = u; u = v; v = t; }
        lowAdj[v] |= 1 << u;          // 记账端点 = 较大端点 v，另一端 u < v
    }
    int len = 1 << n;
    for (int s = 1; s < len; s++) pc[s] = pc[s >> 1] + (s & 1);

    pw2[0] = 1;
    for (int i = 1; i <= m; i++) pw2[i] = (int)(2LL * pw2[i - 1] % MOD);
    eIn[0] = 0;
    gAll[0] = 1;
    for (int s = 1; s < len; s++) {
        int low = s & (-s);
        int v = __builtin_ctz((unsigned)low);            // 最低位
        eIn[s] = eIn[s ^ low] + pc[allAdj[v] & (s ^ low)];
        gAll[s] = pw2[eIn[s]];
    }

    // ── 连通生成子图数 g(S) ──
    for (int S = 1; S < len; S++) {
        if ((S & (S - 1)) == 0) { con[S] = 1; continue; }   // 单点
        int low = S & (-S), rest = S ^ low;
        ll val = gAll[S];
        for (int sub = rest; ; sub = (sub - 1) & rest) {    // T ⊇ low, T ⊊ S
            int T = sub | low;
            if (T != S) val -= (ll)con[T] * gAll[S ^ T] % MOD;
            if (sub == 0) break;
        }
        val %= MOD;
        if (val < 0) val += MOD;
        con[S] = (int)val;
    }

    // ── 逐层转移 u = 0,1,...,n-1 ──
    for (int S = 0; S < len; S++) fcur[S] = con[S];
    for (int i = 1; i <= n; i++) {
        int u = i - 1;
        int bit = 1 << u;
        for (int S = 0; S < len; S++) {
            if (S & bit) {
                arr[S] = fcur[S];
            } else {
                int e = pc[lowAdj[u] & S];
                arr[S] = e ? (int)((ll)(MOD - fcur[S]) * e % MOD) : 0;
            }
        }
        subexp(n, arr, res);
        for (int S = 0; S < len; S++)
            if (S & bit) fcur[S] = res[S];
    }
    printf("%d\n", fcur[len - 1]);
    return 0;
}
