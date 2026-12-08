// UOJ #740 【ZJOI2022】树
// 计数两棵 n 点树（T1 递增：父亲 < 儿子，根 1；T2 递减：父亲 > 儿子，根 n），
// 要求两棵树的叶子集互补；对每个 n=2..N 输出方案数 mod M（M 任意，未必是质数）。
//
// 做法（Mobius 反演 + 一维链 DP，O(N^3/6)，只含 +/*，故 M 任意皆可）：
//  记 X = T1 的非叶集 = T2 的叶集，Y = [n]\X。
//  F(X) = #{f:{2..n}->X, f(j)<j, 满射},  G(Y) = #{h:{1..n-1}->Y, h(j)>j, 满射}
//  答案 a_n = sum_X F(X)G(X^c)。
//  用"至多"版本 Pi1(T)=prod_{j=2..n}|T∩[1,j-1]|、Pi2(U)=prod_{j=1..n-1}|U∩[j+1,n]|，
//  两次子集 Mobius 反演后 X 的求和是自由的（2^{n-|T|-|U|} 个 X，符号恒定），得
//    a_n = sum_{T,U 不交} (-2)^{n-|T|-|U|} Pi1(T) Pi2(U)。
//  逐位置扫 j=1..n，状态 (t,c)：t=|T∩[1,j-1]|（Pi1 的因子 t），c=|U∩[j,n]|（Pi2 的因子 c-[j∈U]），
//  每个位置三种决策：入 T / 入 U / 都不入（权 -2）。
//  n 只出现在"最后一位"的处理上，所以一遍扫下去可以同时得到所有 n 的答案。
#include <cstdio>
#include <cstdlib>

typedef unsigned long long u64;

static int N;
static u64 M;
static int W;                  /* W = N+1，dp[t*W+c] */
static u64 *dp, *nd;

int main(void) {
    if (scanf("%d %llu", &N, &M) != 2) return 0;
    if (N < 2) return 0;
    W = N + 1;
    size_t SZ = (size_t)W * (size_t)W;
    dp = (u64 *)calloc(SZ, sizeof(u64));
    nd = (u64 *)calloc(SZ, sizeof(u64));
    if (!dp || !nd) return 0;

    /* DP_0：位置 0 之前，t=0，c=|U| 取遍 0..N（对 |U| 求和） */
    for (int K = 0; K <= N; K++) dp[(size_t)0 * W + K] = 1 % M;

    /* 处理位置 1（Pi1 在 j=1 无因子；Pi2 因子 = c-[1 in U]） */
    for (int K = 0; K <= N - 1; K++) {
        /* 入 T：t=1,c=K，因子 K */
        size_t a = (size_t)1 * W + K;
        nd[a] = (nd[a] + (u64)K) % M;
        /* 入 U：c=K-1，因子 K-1 */
        if (K >= 1) {
            size_t b = (size_t)0 * W + (K - 1);
            nd[b] = (nd[b] + (u64)(K - 1)) % M;
        }
        /* 都不入：权 -2K */
        size_t z2 = (size_t)0 * W + K;
        u64 sub = (2ULL * (u64)K) % M;
        nd[z2] = (nd[z2] + M - sub % M) % M;
    }
    { u64 *tmp = dp; dp = nd; nd = tmp; }

    for (int j = 2; j <= N; j++) {
        /* ---- 位置 j 当作"最后一位"：无 Pi2 因子，要求末态 c=0 ---- */
        u64 ans = 0;
        for (int t = 0; t <= j - 1; t++) {
            u64 v1 = dp[(size_t)t * W + 1];
            u64 v0 = dp[(size_t)t * W + 0];
            u64 v = (v1 + M - v0) % M;        /* dp[t][1] - dp[t][0] */
            ans = (ans + v * (u64)t) % M;
        }
        printf("%llu\n", ans);

        if (j == N) break;                    /* 不再需要 DP_N */

        /* ---- 位置 j 的通用转移，得到 DP_j（供 n=j+1 之后使用） ----
           new[t][c] = c * ( (t-1)*dp[t-1][c] + t*(dp[t][c+1] - 2*dp[t][c]) )
           t 范围 0..j，c 范围 0..N-j；t=0 无贡献，t=j 只由 dp[j-1][c] 贡献。 */
        int cmax = N - j;
        for (int c = 0; c <= cmax; c++) nd[(size_t)0 * W + c] = 0;   /* t=0 行清零 */
        for (int t = 1; t <= j; t++) {
            u64 *cur = dp + (size_t)t * W;
            u64 *prv = dp + (size_t)(t - 1) * W;
            u64 *out = nd + (size_t)t * W;
            u64 tt = (u64)t;
            if (t == j) {
                /* 只能由 t-1=j-1 的"入 T"得到 */
                u64 k = (u64)(j - 1) % M;
                for (int c = 0; c <= cmax; c++) {
                    u64 val = k * prv[c] % M * (u64)c % M;
                    out[c] = val;
                }
            } else {
                u64 km = (u64)(t - 1) % M;
                u64 two = 2ULL % M;
                for (int c = 0; c <= cmax; c++) {
                    u64 s = (km * prv[c] + tt * ((cur[c + 1] + M - (two * cur[c]) % M) % M)) % M;
                    out[c] = s * (u64)c % M;
                }
            }
        }
        { u64 *tmp = dp; dp = nd; nd = tmp; }
    }
    return 0;
}
