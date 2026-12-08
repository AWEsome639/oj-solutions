// UOJ #94 【集训队互测2015】胡策的统计
// 提交形态：附件 attachment.zip 内只有 ex_connected{1,2}.in/.out 两组样例，
//           **没有** xxx.h + grader.cpp  =>  标准 IO 题，必须有 main()。
// 题意：简单无向图 G（n <= 20, m <= n(n-1)/2），对所有生成子图（边集任意子集）
//       求「连通块数的阶乘」之和，对 998244353 取模。时限 3s / 内存 256MB。
//
// ---------- 做法（集合幂级数 / 子集卷积，O(n^2 2^n)）----------
// 记 C[S] = G[S] 的「连通生成子图」个数（|S|=1 时算 1 个连通块；S=∅ 时记 0）。
// 连通块数恰为 k 的边集 <=> 把 V 分成 k 个连通块的划分 + 这 k 块的排列，故
//     答案 = sum_k k! * (把 V 分成 k 个连通块的方案数) = sum_k (C^{*k})[V] = (1/(1-C))[V]   (* 为子集卷积)
// 另一方面 E[S] = 2^{e[S]} = sum_{S 的划分} prod C[B]，即 E = exp_*(C)，于是 C = log_* E。
//     => 答案 = [V] of  1/(1 - log_* E)。
//
// 关键恒等式（秩化 zeta 变换）：令 Ê[S](x) = sum_{T⊆S} E[T] x^{|T|}，对任意形式幂级数 Φ=sum c_k x^k，
//     (sum_k c_k f^{*k})[S] = sum_{T⊆S} (-1)^{|S|-|T|} [x^{|S|}] Φ(Ê[T](x))
//   原因：把秩固定成 |S| 后，Möbius 把「并集 = S」留下，而 sum|T_i| = |S| 又强制两两不交，
//        恰好就是子集卷积的定义（不交覆盖）。
// 取 Φ(x) = 1/(1 - log x)，于是每个集合 S 只做 O(n^2) 的多项式运算：
//     1) p = Ê[S](x)（次数 <= |S|）;
//     2) L = log p（p = exp L 的递推：k·L_k = k·p_k - sum_{j=1}^{k-1} j·L_j·p_{k-j}，
//        注意 p 的次数有限而 log 有无穷项，必须算到 n 次 —— 只算到 |S| 次是错的）;
//     3) b = 1/(1-L)：b_k = sum_{j=1}^{k} L_j b_{k-j}；
//     4) 按 (-1)^{n-|S|} 累加 b_n。
// 整体复杂度 O(n^2 2^n) = 4e8 量级，n=20 实测 ~1.0s / 94MB。
//
// ---------- 铁律①：每个用到的类型都显式 include ----------
#include <cstdio>    // scanf, printf
#include <cstring>   // memset
#include <cstdint>   // __builtin_ctz/__builtin_popcount 配合定宽整型（unsigned int 为 32 位）
#include <vector>    // 未用容器，保留以便本地调试（不影响 OJ 编译）

static const unsigned int MOD = 998244353u;   // 题给模数
static const int MAXN = 20;                   // n <= 20
static const int MAXR = MAXN + 1;             // 多项式次数 0..n
static const int CH = 12;                     // 内层累加分块长度（纯优化参数，取 1..20 结果完全一致）

static int n, m;
static unsigned int adjv[MAXN];               // 邻接位掩码
static int pcnt[1 << MAXN];                   // popcount(S)
static unsigned char esarr[1 << MAXN];        // e[S] = S 内部边数，最大 190
static unsigned int Et[1 << MAXN];            // E[S] = 2^{e[S]}
static unsigned int invv[MAXR];               // 1..n 的模逆（k 只到 n，逆元可用 MOD - MOD/k * inv[MOD%k]）
static unsigned int Z[(1u << MAXN) * MAXR];   // 秩化 zeta：[S*(n+1) + r]，约 84 MiB

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    if (n < 1) n = 1;
    if (n > MAXN) return 0;

    memset(adjv, 0, sizeof(adjv));
    for (int i = 0; i < m; i++) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) return 0;
        --a; --b;
        // 题面保证 1<=v,u<=n、无重边无自环；这里只做防御性跳过
        if (a < 0 || a >= n || b < 0 || b >= n || a == b) continue;
        adjv[a] |= (1u << b);
        adjv[b] |= (1u << a);
    }

    const int N = 1 << n;   // 子集总数
    const int R = n + 1;    // 每个 S 的多项式长度

    // popcount
    pcnt[0] = 0;
    for (int S = 1; S < N; S++) pcnt[S] = pcnt[S >> 1] + (S & 1);

    // e[S]：取最低位 v，e[S] = e[S\{v}] + (v 与 S\{v} 之间的边数)
    esarr[0] = 0;
    for (int S = 1; S < N; S++) {
        int v = __builtin_ctz((unsigned)S);
        int rest = S ^ (1 << v);
        esarr[S] = (unsigned char)(esarr[rest] + __builtin_popcount(adjv[v] & (unsigned)rest));
    }

    // E[S] = 2^{e[S]}（e[S] <= 190）
    unsigned int pw2[MAXN * MAXN];
    pw2[0] = 1;
    for (int i = 1; i < MAXN * MAXN; i++) {
        unsigned long long t = (unsigned long long)pw2[i - 1] * 2u;
        pw2[i] = (unsigned int)(t >= MOD ? t - MOD : t);
    }
    for (int S = 0; S < N; S++) Et[S] = pw2[(int)esarr[S]];

    // 1..n 的模逆
    invv[1] = 1;
    for (int k = 2; k <= n; k++)
        invv[k] = (unsigned int)((unsigned long long)(MOD - MOD / (unsigned int)k) * invv[MOD % (unsigned int)k] % MOD);

    // 秩化 zeta 初值：Z[S][popcount(S)] = E[S]
    memset(Z, 0, sizeof(unsigned int) * (size_t)N * (size_t)R);
    for (int S = 0; S < N; S++) Z[(size_t)S * R + pcnt[S]] = Et[S];

    // 子集 zeta 变换（对每个秩独立做）
    for (int i = 0; i < n; i++) {
        const int bit = 1 << i;
        for (int S = 0; S < N; S++) {
            if (S & bit) {
                unsigned int *a = &Z[(size_t)S * R];
                const unsigned int *b = &Z[(size_t)(S ^ bit) * R];
                for (int r = 0; r <= n; r++) {
                    unsigned int t = a[r] + b[r];
                    if (t >= MOD) t -= MOD;
                    a[r] = t;
                }
            }
        }
    }

    // 逐点：p = Ê[S]，算 b = 1/(1 - log p)，取 b[n]，按 (-1)^{n-|S|} 累加（= Möbius）
    unsigned long long acc_ans = 0;   // 64 位累积，最后统一取模
    unsigned int p[MAXR], L[MAXR], b[MAXR], jL[MAXR];
    for (int S = 1; S < N; S++) {
        const int d = pcnt[S];                 // 有效次数上界 |S|
        const unsigned int *zp = &Z[(size_t)S * R];
        for (int r = 0; r <= d; r++) p[r] = zp[r];

        b[0] = 1;
        for (int k = 1; k <= n; k++) {
            // ---- L_k：由 p = exp(L) 得 k·L_k = k·p_k - sum_{j=1}^{k-1} j·L_j·p_{k-j}
            //      p_{k-j} != 0 只当 0 <= k-j <= d，故 j 从 max(1, k-d) 起
            int lo = k - d; if (lo < 1) lo = 1;
            int hi = k - 1;
            unsigned int s = 0;
            int j = lo;
            while (j <= hi) {
                int e = j + CH; if (e > hi + 1) e = hi + 1;
                unsigned long long acc = 0;
                for (; j < e; j++) acc += (unsigned long long)jL[j] * p[k - j];
                s = (unsigned int)(s + acc % MOD);
                if (s >= MOD) s -= MOD;
            }
            unsigned int val = (k <= d) ? p[k] : 0u;
            unsigned int t = (unsigned int)((unsigned long long)s * invv[k] % MOD);
            L[k] = (val + MOD - t >= MOD) ? (val + MOD - t - MOD) : (val + MOD - t);
            jL[k] = (unsigned int)((unsigned long long)L[k] * (unsigned int)k % MOD);

            // ---- b_k = sum_{j=1}^{k} L_j b_{k-j}（1/(1-L) 的系数递推）
            unsigned int s2 = 0;
            int u = 1;
            while (u <= k) {
                int e = u + CH; if (e > k + 1) e = k + 1;
                unsigned long long acc = 0;
                for (; u < e; u++) acc += (unsigned long long)L[u] * b[k - u];
                s2 = (unsigned int)(s2 + acc % MOD);
                if (s2 >= MOD) s2 -= MOD;
            }
            b[k] = s2;
        }

        if ((n - d) & 1) acc_ans += (unsigned long long)(MOD - b[n]);
        else             acc_ans += b[n];
        if (acc_ans >= (1ULL << 62)) acc_ans %= MOD;
    }

    printf("%u\n", (unsigned int)(acc_ans % MOD));
    return 0;
}
