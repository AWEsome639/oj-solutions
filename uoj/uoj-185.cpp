// UOJ #185 【ZJOI2016】小星星
// 标准 IO（附件仅 ex_star*.in/ans，无 grader.cpp），必须有 main。
// 题意：给定 n 点 m 边原图 G 与 n 点树 T。求双射 f: V(T) -> V(G) 的个数，
//       使得 T 的每条边 (u,v) 满足 (f(u),f(v)) in E(G)。
// 做法：子集容斥。对每个非空点集 S ⊆ V(G)（|S|=k），令 f(S) = 把 T 映到 S 内
//       （允许非单射，即像可重复）且满足边约束的映射数，树形 DP 计算。
//       由容斥，恰好把 T 的双射到 G 全部 n 点（即像集恰为 V）的数量
//       ans = sum_{S != 空} (-1)^{n-|S|} * f(S)。
// 复杂度 O(2^n * n^3)，n<=17。中间量 f(S) <= n^n 可达 1.7e17 量级以上的
// 组合量（最坏 17^17 ≈ 8.3e20），故 DP/累加一律用 unsigned __int128，
// 只在最后转十进制输出（最终答案 <= n! <= 17! ≈ 3.56e14）。

#include <cstdio>
#include <cstring>

typedef unsigned __int128 u128;

static int n, m;
static unsigned int adjmask[17];          // 原图邻接位掩码
static int tadj[17][17], tdeg[17];        // 树邻接表
static int par_[17], order_[17], nOrder;  // 树的先序与父亲（根为 0）
static u128 dp[17][17];                   // dp[v][j]：v 的子树映到 S，v->j 的方案数
static int pts[17];

static void dfs(int u, int p) {
    par_[u] = p;
    order_[nOrder++] = u;
    for (int i = 0; i < tdeg[u]; ++i) {
        int v = tadj[u][i];
        if (v != p) dfs(v, u);
    }
}

// 打印 u128 十进制
static void print_u128(u128 x) {
    if (x == 0) { putchar('0'); putchar('\n'); return; }
    char buf[48];
    int len = 0;
    while (x > 0) {
        buf[len++] = '0' + (int)(x % 10);
        x /= 10;
    }
    while (len > 0) putchar(buf[--len]);
    putchar('\n');
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    memset(adjmask, 0, sizeof(adjmask));
    for (int i = 0; i < m; ++i) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        --u; --v;
        if (u == v) continue;
        adjmask[u] |= 1u << v;
        adjmask[v] |= 1u << u;
    }
    memset(tdeg, 0, sizeof(tdeg));
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        --u; --v;
        if (tdeg[u] < 17) tadj[u][tdeg[u]++] = v;
        if (tdeg[v] < 17) tadj[v][tdeg[v]++] = u;
    }
    if (n == 0) { puts("0"); return 0; }
    if (n == 1) { puts("1"); return 0; }   // 空边集，唯一的一一对应

    nOrder = 0;
    dfs(0, -1);

    const unsigned int full = (1u << n) - 1;
    u128 res = 0;

    for (unsigned int mask = 1; mask <= full; ++mask) {
        const int k = __builtin_popcount(mask);
        int c = 0;
        for (int i = 0; i < n; ++i)
            if ((mask >> i) & 1u) pts[c++] = i;

        // 逆先序 = 子树先算完
        for (int oi = nOrder - 1; oi >= 0; --oi) {
            const int v = order_[oi];
            const int pv = par_[v];
            for (int jj = 0; jj < k; ++jj) {
                const int j = pts[jj];
                u128 val = 1;
                for (int ci = 0; ci < tdeg[v]; ++ci) {
                    const int u2 = tadj[v][ci];
                    if (u2 == pv) continue;
                    u128 s = 0;
                    unsigned int nb = adjmask[j] & mask;
                    while (nb) {
                        const int t = __builtin_ctz(nb);
                        nb &= nb - 1;
                        s += dp[u2][t];
                    }
                    if (s == 0) { val = 0; break; }
                    val *= s;
                }
                dp[v][j] = val;
            }
        }

        u128 f = 0;
        for (int jj = 0; jj < k; ++jj) f += dp[0][pts[jj]];

        if (((n - k) & 1) == 0) res += f;
        else res -= f;
    }

    print_u128(res);
    return 0;
}
