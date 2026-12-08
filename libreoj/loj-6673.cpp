// LibreOJ #6673  EntropyIncreaser 与山林
//
// 题意（按官方题解口径，并用样例核对过）：
//   给定 n 阶简单无向图 G=(V,E)，求边子集 E' ⊆ E 的个数，使生成子图 (V,E')
//   是欧拉图，答案 mod 998244353。
//   "生成子图"= 顶点集仍是全部 n 个点；(V,E') 是欧拉图 ⇔ 所有点度数为偶
//   且 (V,E') 连通（n≥2 时有孤立点就不连通）。
//   样例 n=4,m=5：偶度边集共 4 个（空、两个三角形、一个 4-圈），其中只有
//   4-圈 {1-4,1-3,2-4,2-3} 覆盖全部 4 个点且连通，故答案是 1。
//   若按"只数被选中的点"口径会得到 3，与样例矛盾，故必须按生成子图计数。
//   n=1,m=0 时单点空图是欧拉图，答案 1（与 exp 分解给出的 f[{1}]=1 一致）。
//
// ───────────────────────────── 推导 ─────────────────────────────
// 记 e[S] = G 在 S 内的边数，c[S] = 导出子图 G[S] 的连通块数。
// 令 g[S] = 在 G[S] 中选边、使每个点度数均为偶数的方案数，则
//        g[∅] = 1,   g[S] = 2^{e[S] - |S| + c[S]}.
// 证明 1（线性代数）：G[S] 的关联矩阵在 GF(2) 上秩 = |S| - c[S]；"每点度数为
//   偶"正是它的零空间（每条边给两端各异或 1，要求最终全 0），故方案数
//   = 2^{e[S] - rank} = 2^{e[S]-|S|+c[S]}。
// 证明 2（双射）：取 G[S] 的一棵生成森林（|S|-c[S] 条边），其余边任意选；
//   从叶子往根消，森林边被度数奇偶唯一确定（该点当前度为奇就选父边），
//   故方案数同样是 2^{e[S]-|S|+c[S]}。两证一致。
//
// 令 f[S] = 在 G[S] 中选边、使 (S,E') 连通且每点度数为偶的方案数
// （即 S 上的欧拉图数；|S|=1 时 f=1，单点空图按欧拉图计）。
// 任一偶度边集按连通块唯一分解为若干欧拉图（孤立点 = 单点块），且块之间
// 没有边。用集合幂级数（乘法 = 不交并的子集卷积）写就是
//        G(x) = exp(F(x))   ⇔   F = log G,   答案 = f[V].
//
// 计算 F = log G（ranked zeta 变换）：
//   1) 对每个秩 k 做子集 zeta：Fhat_k[S] = Σ_{T⊆S, |T|=k} g[T]。
//   2) 固定 S，把 Fhat_·[S] 看成多项式 P_S(y)=Σ_k Fhat_k[S] y^k（P_S(0)=1），
//      逐点求 Q_S = log P_S。
//   3) 只在秩 n 上做一次 Möbius 反演（对角线）：
//         f[V] = Σ_{S⊆V} (-1)^{n-|S|} [y^n] Q_S.
//   正确性：把 log P_S 展开为 Σ_{r≥1} (-1)^{r-1}(P_S-1)^r / r，[y^k] 的每一项
//   对应一个有序 r 元组 (B_1..B_r)，B_i ⊆ S 非空，Σ|B_i| = k，权 Π g[B_i]/r!。
//   对 T（|T|=k）做 Möbius 和 Σ_{S: U⊆S⊆T} (-1)^{|T|-|S|}，其中 U=∪B_i，
//   该和仅在 U=T 时为 1；而 Σ|B_i| = |T| = |U| 又强制各 B_i 两两不交、并为 T。
//   于是剩下的正是"把 T 无序划分成若干块、每块权 g[B] 再除以 r!"的和，
//   即集合幂级数 log 的系数 f[T]。所以只需要秩 n 这一条对角线，不必对每个
//   秩都做逆 zeta。
//   逐点 log 用 P·G' = P' 的系数递推（G_i 即 [y^i] log P）：
//         i·G_i = i·P_i - Σ_{j=1}^{i-1} j·G_j·P_{i-j},  G_i <- G_i / i.
//
// 复杂度：时间 O(2^n·n^2)（n 遍 zeta + 逐点 log），
//         空间 O(2^n·n)（(n+1) 个长度 2^n 的 int，n=20 约 88 MB）。
//
// ───────────────────────── 子任务覆盖表 ─────────────────────────
//   子任务                做法                     本解覆盖
//   10%  n≤6              通用 O(2^n n^2)          是
//   30%  n≤16             通用                     是（2^16·16^2 ≈ 1.7e7）
//   20%  n≤20 完全图      通用（无需特殊公式）      是
//   20%  n≤18             通用                     是
//   20%  n≤20             通用，6s 内              是（实测见附注）
//
// 端点/边界自检：n=1,m=0 → 1；n≥2 且 G 不连通 → 0；树 → 0；纯环 C_n → 1；
//   K_2..K_7 = 0,1,3,38,720,26614，均与暴力枚举一致；C_20 = 1；两个 10-环 = 0。
//   实测（本机 Apple M 系, -O2）：n=20 完全图 0.87s user / 94.7MB RSS，K20 答案
//   466874086（与独立 O(3^n) 子集 DP 在 n≤12 的 40 组随机图 + K12/C12/P12 全部一致）。
// 注释：所有下标 < 2^20，1<<b 中 b<20（无 int 移位数 ≥32 的 UB）；乘法一律
//   long long 承接后取模；没有 clamp，也没有静默截断。C++14 兼容。

#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int MAXN = 20;
static const int MAXS = 1 << MAXN;  // 1048576

int n, m, N;
int adjv[MAXN];          // 邻接位掩码
int eIn[MAXS];           // e[S]：S 内边数
unsigned char cc[MAXS];  // c[S]：G[S] 连通块数（≤20）

// 秩 k 的 zeta 数组：F[k][S] = Σ_{T⊆S, |T|=k} g[T]；n=20 时约 88 MB
static int F[MAXN + 1][MAXS];

int pw2[512];     // 2 的幂（指数 ≤ m ≤ 190，留余量）
int invv[MAXN + 1];  // 1..n 的模逆元

static int modpow(long long b, long long e) {
    long long r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1LL) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return (int)r;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; ++i) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        --u; --v;
        adjv[u] |= 1 << v;
        adjv[v] |= 1 << u;
    }
    N = 1 << n;

    pw2[0] = 1;
    for (int i = 1; i <= 500; ++i) pw2[i] = (int)(2LL * pw2[i - 1] % MOD);

    // e[S]：抠掉最低位 v，加上 v 与 S 中其余点的边数
    eIn[0] = 0;
    for (int S = 1; S < N; ++S) {
        int lb = S & -S;
        int v = __builtin_ctz((unsigned)lb);
        eIn[S] = eIn[S ^ lb] + __builtin_popcount((unsigned)(adjv[v] & (S ^ lb)));
    }

    // c[S]：对每个 S 在诱导子图上 flood fill（n≤20，总计约 2^n·n 次位运算）
    cc[0] = 0;
    for (int S = 1; S < N; ++S) {
        int rest = S, comps = 0;
        while (rest) {
            ++comps;
            int vis = rest & -rest;      // 当前连通块的种子
            int frontier = vis;
            while (frontier) {
                int b = frontier & -frontier;
                frontier ^= b;
                int v = __builtin_ctz((unsigned)b);
                int nw = adjv[v] & rest & ~vis;  // 块内未访问的邻点
                vis |= nw;
                frontier |= nw;
            }
            rest ^= vis;                 // 去掉整个连通块
        }
        cc[S] = (unsigned char)comps;
    }

    // g[S] = 2^{e[S]-|S|+c[S]}，恰好放在秩 |S| 的位置
    for (int S = 0; S < N; ++S) {
        int pc = __builtin_popcount((unsigned)S);
        int ex = eIn[S] - pc + (int)cc[S];   // = 圈空间维数，恒 ≥0
        F[pc][S] = pw2[ex];
    }

    // 对每个秩做子集 zeta 变换（原地，按块扫描保证连续访存）
    for (int k = 0; k <= n; ++k) {
        int *A = F[k];
        for (int b = 0; b < n; ++b) {
            int step = 1 << b;
            int jump = step << 1;
            for (int base = 0; base < N; base += jump) {
                int *lo = A + base;
                int *hi = A + base + step;
                for (int i = 0; i < step; ++i) {
                    int x = hi[i] + lo[i];
                    if (x >= MOD) x -= MOD;
                    hi[i] = x;
                }
            }
        }
    }

    for (int i = 1; i <= n; ++i) invv[i] = modpow(i, MOD - 2);

    // 对每个 S 逐点求 log，累加秩 n 的对角线反演
    static int fk[MAXN + 1], Gco[MAXN + 1], Gsc[MAXN + 1];
    long long ans = 0;
    for (int S = 1; S < N; ++S) {
        int pc = __builtin_popcount((unsigned)S);
        for (int k = 0; k <= n; ++k) fk[k] = F[k][S];
        Gco[0] = 0;
        Gsc[0] = 0;
        for (int i = 1; i <= n; ++i) {
            long long val = (long long)i * fk[i] % MOD;
            int jlo = i - pc;
            if (jlo < 1) jlo = 1;
            // fk[i-j] = 0 当 i-j > pc，故从 max(1,i-pc) 起即可
            for (int j = jlo; j < i; ++j)
                val -= (long long)Gsc[j] * fk[i - j] % MOD;
            val %= MOD;
            if (val < 0) val += MOD;
            int gi = (int)(val * invv[i] % MOD);
            Gco[i] = gi;
            Gsc[i] = (long long)gi * i % MOD;  // 预乘 j，内层少一次乘法取模
        }
        if ((n - pc) & 1) ans -= Gco[n];
        else              ans += Gco[n];
    }
    ans %= MOD;
    if (ans < 0) ans += MOD;
    printf("%d\n", (int)ans);
    return 0;
}
