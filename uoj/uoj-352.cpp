// UOJ #352 新年的五维几何
// -----------------------------
// 模型（先写模型再写码）：
//   x_i 在 [l_i, r_i] 上均匀，l_i,r_i 为整数；约束 x_i - x_j >= a_{i,j}（整数）。
//   求 n^2 个约束同时被满足的概率。n <= 5，l_i,r_i,a_ij 均为整数。
//
// 1) 退化：l_i == r_i 时 x_i 是点质量。非退化（活跃）坐标集合 S = { i : l_i < r_i }，
//    只在 S 上取 Lebesgue 积分；非活跃坐标固定为 l_i。
//
// 2) 单位胞分解：因为 l_i,r_i 都是整数，非退化区间 [l_i,r_i] 恰是 (r_i-l_i) 个单位胞
//    [k_i, k_i+1] 的并。每个胞体积相同（=1），所以
//        概率 = (1/ #cells) * sum_cells  Pr_cell(约束成立)
//    其中 #cells = prod_{i in S} (r_i - l_i)（S 为空时 #cells = 1）。
//
// 3) 胞内化为“分数部分”：x_i = k_i + y_i, y_i in [0,1)。约束 x_i - x_j >= a_ij 变成
//        y_i - y_j >= a_ij - (k_i - k_j) =: c   （整数 c）
//    而 y_i - y_j in (-1,1)，故：
//        c >= 1        => 胞内必不满足    => 该胞贡献 0
//        c == 0        => 化为 y_i >= y_j  => 线性序约束
//        c <= -1       => 恒成立          => 无约束
//    单边（一边是固定坐标）同理：y_i >= c 或 y_j <= c，c 为整数，
//        c <= 0 恒成立 / c >= 1 必不满足（左边）；右边对称。
//    等号（y_i = y_j）是零测集，故用严格序的“开腔”计数是精确的。
//
// 4) 胞内体积 = 满足偏序 y_i >= y_j 的排列数 / m!（m = |S|）。
//    因为 {y : y_{p1} < y_{p2} < ... < y_{pm}} 这 m! 个开腔体积各为 1/m!。
//    排列数用“必须在前”的位掩码 DP 数线性扩展（m <= 5，只需 32 个状态）。
//
// 5) 答案 = sum_cells cnt / (m! * #cells)，是分母 <= 5!*10^5 的有理数，double 足够精确。
//
// 输出：一行实数，绝对误差 <= 1e-7。
#include <cstdio>
#include <cstdlib>
#include <cstring>

static int n;
static int L[5], R[5];
static int A[5][5];

int main() {
    if (scanf("%d", &n) != 1) abort();          // 读不到就 abort，不做静默降级
    if (n < 1 || n > 5) abort();                // 超限：abort()
    for (int i = 0; i < n; i++) {
        if (scanf("%d %d", &L[i], &R[i]) != 2) abort();
        if (L[i] < 0 || R[i] > 10 || L[i] > R[i]) abort();
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            if (scanf("%d", &A[i][j]) != 1) abort();
            if (A[i][j] < -10 || A[i][j] > 10) abort();
        }

    // 对角线约束 x_i - x_i = 0 >= A[i][i]；A[i][i] > 0 则整体概率为 0。
    for (int i = 0; i < n; i++)
        if (A[i][i] > 0) { printf("%.10f\n", 0.0); return 0; }

    // 活跃坐标压缩
    int m = 0, idx[5], isAct[5];
    for (int i = 0; i < n; i++) {
        isAct[i] = (L[i] < R[i]);
        idx[i] = isAct[i] ? m++ : -1;
    }
    long long ncells = 1;
    for (int i = 0; i < n; i++) if (isAct[i]) ncells *= (long long)(R[i] - L[i]);

    static int fact[6] = {1, 1, 2, 6, 24, 120};
    long long total = 0;                         // sum of #linear-extensions
    int k[5];
    for (int i = 0; i < n; i++) k[i] = L[i];

    for (;;) {
        // ---- 构造本胞的偏序：pred[v] = 必须排在 v 之前的活跃变量集合 ----
        int pred[5] = {0, 0, 0, 0, 0};
        bool empty = false;
        for (int i = 0; i < n && !empty; i++) {
            for (int j = 0; j < n; j++) {
                if (i == j) continue;            // 对角线已单独判定
                int c = A[i][j] - ((isAct[i] ? k[i] : L[i]) - (isAct[j] ? k[j] : L[j]));
                if (isAct[i] && isAct[j]) {
                    if (c >= 1) { empty = true; break; }      // 胞内必不满足
                    else if (c == 0) pred[idx[i]] |= (1 << idx[j]); // j 必须先于 i
                } else if (isAct[i] && !isAct[j]) {
                    if (c >= 1) { empty = true; break; }      // y_i >= c，c>=1 不可能
                } else if (!isAct[i] && isAct[j]) {
                    if (-c <= 0) { empty = true; break; }     // y_j <= -c，右端<=0 不可能
                } else {
                    if (c > 0) { empty = true; break; }       // 两个都是定点
                }
            }
        }
        if (!empty) {
            // ---- 线性扩展计数（位掩码 DP）----
            int full = 1 << m;
            static long long dp[1 << 5];
            dp[0] = 1;
            for (int S = 1; S < full; S++) {
                long long w = 0;
                for (int v = 0; v < m; v++) {
                    if (!(S >> v & 1)) continue;
                    int sub = S ^ (1 << v);
                    // v 放在 S 的末尾：要求 v 的所有前驱已在 S 内（且 v 不在其自身前驱里）
                    if ((pred[v] & (1 << v)) == 0 && (pred[v] & ~sub) == 0)
                        w += dp[sub];
                }
                dp[S] = w;
            }
            total += dp[full - 1];
        }

        // ---- 进到下一个胞（活跃坐标上的里程表）----
        int t = 0;
        for (; t < n; t++) {
            if (!isAct[t]) continue;
            if (++k[t] < R[t]) break;
            k[t] = L[t];
        }
        if (t >= n) break;   // 全部进位溢出 => 所有胞已枚举完
    }

    double denom = (double)fact[m] * (double)ncells;
    printf("%.10f\n", (double)total / denom);
    return 0;
}
