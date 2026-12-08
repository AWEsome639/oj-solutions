// ============================================================================
// LOJ #2361 「NOIP2016」组合数问题
// https://loj.ac/p/2361
//
// 【题意】
//   给定 t, k；对每组 (n, m) 统计满足下式的二元组 (i, j) 个数：
//       0 <= i <= n, 0 <= j <= min(i, m), 且 k 整除 C(i, j)。
//   数据范围：3 <= n, m <= 2000, 2 <= k <= 21, 1 <= t <= 10000；
//   时限 1000 ms，内存 512 MiB。
//
// 【算法】杨辉三角取模 + 二维前缀和，O(MAXN^2 + t)，MAXN = 2000。
//
// 【正确性证明】
//   1) 余数递推。Pascal 恒等式 C(i,j) = C(i-1,j-1) + C(i-1,j)（1 <= j <= i-1），
//      两边取模 k 得
//          comb[i][j] = (comb[i-1][j-1] + comb[i-1][j]) mod k。
//      归纳可知 comb[i][j] == C(i,j) mod k，故 comb[i][j] == 0 当且仅当 k | C(i,j)。
//      边界 C(i,0) = C(i,i) = 1，即 comb[i][0] = comb[i][i] = 1 % k。
//      实现中两个余数都 < k，其和 < 2k，减一次 k 即归位，无溢出。
//   2) 定义 0/1 矩阵 A[i][j] = 1 当且仅当 j <= i 且 comb[i][j] == 0。
//   3) 定义前缀和 P[i][j] = sum_{i'<=i, j'<=j} A[i'][j']，按标准容斥递推：
//          P[i][j] = P[i-1][j] + P[i][j-1] - P[i-1][j-1] + A[i][j]。
//      每一项非负、递推只依赖左/上/左上，归纳即得矩形和语义。
//   4) 查询答案 = P[n][m]。证明：
//          P[n][m] = sum_{i'=0}^{n} sum_{j'=0}^{m} A[i'][j']。
//      固定 i'，由 A 的定义，j' > i' 时 A[i'][j'] = 0，于是内层和
//          sum_{j'=0}^{m} A[i'][j'] = sum_{j'=0}^{min(i',m)} A[i'][j']，
//      恰为题面要求的 min(i,m) 截断，因此 P[n][m] 就是答案——
//      不需要对 m 做 clamp，也没有“上三角被多算”的问题（那里恒为 0）。
//
// 【边界与坑】
//   - i 从 0 开始：C(0,0)=1，k >= 2 时 1 % k != 0，贡献为 0，但第 0 行必须
//     正确建表，否则前缀和第 1 行会少算/错位。
//   - m > n：题面要求 j <= min(i,m)=i，本做法因上三角恒零自动正确。
//   - k = 2 时组合数大量为偶数；k 较大时可能一个都没有，同一公式覆盖。
//   - 计数上限约为 (n+1)(n+2)/2 <= 2001*2002/2 ≈ 2.0e6，int 足够；
//     两个静态二维数组各 2001*2001*4 ≈ 16.0 MB，共约 32 MB < 512 MB。
//   - 没有静默 clamp：查询下标直接取 (n, m)，由数据范围保证在 [0, 2000]。
// ============================================================================
#include <cstdio>
#include <algorithm>

namespace {

const int MAXN = 2000;

// comb[i][j] = C(i, j) mod k；j > i 的位置不使用（保持 0）。
int comb[MAXN + 1][MAXN + 1];
// pre[i][j] = 矩形 [0..i] x [0..j] 内“好格子”的个数。
int pre[MAXN + 1][MAXN + 1];

}  // namespace

int main() {
    int t, k;
    if (std::scanf("%d%d", &t, &k) != 2) return 0;

    // ---------- 第 0 行：C(0,0) = 1 ----------
    comb[0][0] = 1 % k;                       // k >= 2，此值为 1，写全式便于边界推理
    for (int j = 0; j <= MAXN; ++j) {
        int good = (j == 0 && comb[0][0] == 0) ? 1 : 0;
        pre[0][j] = (j > 0 ? pre[0][j - 1] : 0) + good;
    }

    // ---------- 第 1..MAXN 行：Pascal 递推 + 二维前缀和 ----------
    for (int i = 1; i <= MAXN; ++i) {
        comb[i][0] = 1 % k;
        comb[i][i] = 1 % k;
        for (int j = 1; j < i; ++j) {
            int s = comb[i - 1][j - 1] + comb[i - 1][j];
            if (s >= k) s -= k;               // 两项均 < k，和 < 2k
            comb[i][j] = s;
        }
        for (int j = 0; j <= MAXN; ++j) {
            int good = (j <= i && comb[i][j] == 0) ? 1 : 0;
            int up = pre[i - 1][j];
            int left = (j > 0) ? pre[i][j - 1] : 0;
            int upleft = (j > 0) ? pre[i - 1][j - 1] : 0;
            pre[i][j] = up + left - upleft + good;
        }
    }

    // ---------- 回答询问 ----------
    for (int q = 0; q < t; ++q) {
        int n, m;
        if (std::scanf("%d%d", &n, &m) != 2) return 0;
        std::printf("%d\n", pre[n][m]);
    }
    return 0;
}
