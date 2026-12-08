// UOJ #721 【UER #10】重构元宇宙 加强版
// 交互题：实现 distance.h 中的
//   std::vector<std::vector<double>> solve(int n, int k, int lim);
// 无 main（由 grader.cpp 提供）。
//
// 与 #707 的题面差异仅三处：query 由 int 改 double、坐标由整数改实数、
// 删除「坐标按 [-v,v] 等概率随机生成」的保证（=> hack 可对抗构造近退化）。
// n/k/lim 上界、eps=1e-6、max(1,D) 分母、2s/512MB 全部不变，故 707 的框架直接沿用。
//
// 做法：以 0 号为原点做「列主元 Gram-Schmidt」：
//   - 先问出 d(0,i)^2 全部 (n-1 次)
//   - 每次挑当前（到已张成子空间）剩余平方距离最大的点 j 作为新基方向
//   - u = v_j/||v_j||, A[i][r] = (<p_i-p_0, p_j-p_0> - <A_i,A_j>)/||v_j||
//     其中 <p_i-p_0,p_j-p_0> = (d0i + d0j - d(i,j)^2)/2   (query 返回平方距离)
//   - 补零到 k 维输出即等距嵌入
// 询问次数 = (n-1) + r(n-2), r = min(k,n-1)，恒 <= n(k+1) <= lim（证明见 .md）
#include "distance.h"

#include <vector>
#include <cmath>
#include <algorithm>

typedef long double ld;

std::vector<std::vector<double>> solve(int n, int k, int lim) {
    (void)lim;
    std::vector<std::vector<double>> out;
    if (n <= 0) return out;
    out.assign(n, std::vector<double>(k, 0.0));
    if (n == 1 || k <= 0) return out;

    // ---- 1. 以 0 号为原点 ----
    std::vector<ld> d0((size_t)n, 0.0L);
    ld maxd0 = 0.0L;
    for (int i = 1; i < n; i++) {
        d0[i] = (ld)query(0, i);
        if (d0[i] > maxd0) maxd0 = d0[i];
    }

    // 「视作恰在已张成子空间内」的阈值。721 的 query 已是 double（非精确整数），
    // 阈值必须两侧夹：下夹 cross 的噪声地板（~2e-14*(1+maxd0)），
    // 上夹 drop 支的误差 2*sqrt(tau) <= 1e-6*max(1,D)。1e-13 落在 [2e-14, 2.5e-13] 内。
    const ld tau = 1e-13L * (1.0L + maxd0);

    const int r_max = std::min(k, n - 1);
    std::vector<ld> A((size_t)n * (size_t)k, 0.0L);   // 扁平 A[i*k+t]
    std::vector<char> used((size_t)n, 0);

    int r = 0;
    while (r < r_max) {
        // 2. 主元：到已张成子空间剩余平方距离最大者（带主元 = Cholesky pivoting）
        int best = -1;
        ld bv = -1.0L;
        for (int i = 1; i < n; i++) {
            if (used[i]) continue;
            const ld *Ai = &A[(size_t)i * (size_t)k];
            ld s2 = 0.0L;
            for (int t = 0; t < r; t++) s2 += Ai[t] * Ai[t];
            const ld ri = d0[i] - s2;          // 每轮重算，不用增量累加
            if (ri > bv) { bv = ri; best = i; }
        }
        if (best < 0 || !(bv > tau)) break;    // 剩余全在噪声尺度内 => 丢弃
        const int j = best;
        used[j] = 1;

        const ld sq = std::sqrt(bv);
        const ld inv = 1.0L / sq;
        const ld d0j = d0[j];
        ld *Aj = &A[(size_t)j * (size_t)k];

        // 3. 每个点在新方向上的坐标
        for (int i = 0; i < n; i++) {
            ld *Ai = &A[(size_t)i * (size_t)k];
            ld nw;
            if (i == j) {
                nw = sq;                        // <v_j, p_j-p_0> = ||v_j||^2
            } else if (i == 0) {
                nw = 0.0L;                      // 原点在自身方向上的坐标恒 0
            } else {
                const ld cross = (d0[i] + d0j - (ld)query(i, j)) * 0.5L;
                ld dot = 0.0L;
                for (int t = 0; t < r; t++) dot += Ai[t] * Aj[t];
                nw = (cross - dot) * inv;
            }
            Ai[r] = nw;
        }
        r++;
    }

    // 4. 输出（补零到 k 维）
    for (int i = 0; i < n; i++)
        for (int t = 0; t < r; t++) out[i][t] = (double)A[(size_t)i * (size_t)k + t];
    return out;
}
