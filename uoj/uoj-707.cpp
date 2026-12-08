// UOJ #707 【UER #10】重构元宇宙
// 交互题：实现 distance.h 中的
//   std::vector<std::vector<double>> solve(int n, int k, int lim);
// 无 main（由 grader.cpp 提供）。
//
// 做法：以 0 号为原点，在“抽象内积空间”里做「列主元 Gram-Schmidt」：
//   - 先问出 d(0,i)^2 全部 (n-1 次)
//   - 每次挑当前（到已张成子空间）剩余平方距离最大的点 j 作为新的基向量
//   - u_{r+1} = v_j / sqrt(||v_j||^2)，v_j = (p_j-p_0) - proj
//   - 对每个 i：<p_i-p_0, u_{r+1}> = (cross(i,j) - <A_i,A_j>) / ||v_j||
//     其中 cross(i,j) = (d(0,i)^2 + d(0,j)^2 - d(i,j)^2)/2
//   - 于是 A_i 就是 p_i-p_0 在一组标准正交基下的坐标；补零到 k 维输出即等距嵌入
// 询问次数 = (n-1) + r*(n-2)，r = min(k, n-1)，恒 <= n(k+1) <= lim。
#include "distance.h"

#include <vector>
#include <cmath>
#include <algorithm>
#include <cstdlib>

typedef long double ld;

std::vector<std::vector<double>> solve(int n, int k, int lim) {
    (void)lim;
    std::vector<std::vector<double>> out;
    if (n <= 0) return out;
    out.assign(n, std::vector<double>(k, 0.0));
    if (n == 1) return out;

    // ---- 1. 以 0 号为原点 ----
    std::vector<ld> d0((size_t)n, 0.0L);
    ld maxd0 = 0.0L;
    for (int i = 1; i < n; i++) {
        d0[i] = (ld)query(0, i);
        if (d0[i] > maxd0) maxd0 = d0[i];
    }

    // 视作“恰在已张成子空间内”的阈值：噪声 ~ eps*maxd0，取远大于噪声、
    // 又远小于「丢弃后会引起超差」的尺度
    const ld tau = 1e-14L * (1.0L + maxd0);

    const int r_max = std::min(k, n - 1);
    // 扁平存储 A[i*k + t]
    std::vector<ld> A((size_t)n * (size_t)k, 0.0L);
    std::vector<char> used((size_t)n, 0);

    int r = 0;
    while (r < r_max) {
        // 2. 主元：到已张成子空间的剩余平方距离最大者
        //    残差每轮从 d0[i] - sum A[i][t]^2 重新算，避免增量累加的漂移
        int best = -1;
        ld bv = -1.0L;
        for (int i = 1; i < n; i++) {
            if (used[i]) continue;
            const ld *Ai = &A[(size_t)i * (size_t)k];
            ld s2 = 0.0L;
            for (int t = 0; t < r; t++) s2 += Ai[t] * Ai[t];
            ld ri = d0[i] - s2;
            if (ri > bv) { bv = ri; best = i; }
        }
        if (best < 0 || !(bv > tau)) break;
        const int j = best;
        used[j] = 1;

        const ld sq = std::sqrt(bv);
        const ld inv = 1.0L / sq;
        ld *Aj = &A[(size_t)j * (size_t)k];
        ld d0j = d0[j];

        // 3. 每个点在新方向上的投影系数
        for (int i = 0; i < n; i++) {
            ld *Ai = &A[(size_t)i * (size_t)k];
            ld nw;
            if (i == j) {
                nw = sq;                        // <v_j, p_j-p_0> = ||v_j||^2
            } else if (i == 0) {
                nw = 0.0L;                      // 原点到自身方向的投影
            } else {
                ld cross = (d0[i] + d0j - (ld)query(i, j)) * 0.5L;
                ld dot = 0.0L;
                for (int t = 0; t < r; t++) dot += Ai[t] * Aj[t];
                nw = (cross - dot) * inv;
            }
            Ai[r] = nw;
        }
        r++;
    }

    // 4. 输出（补零到 k 维）
    for (int i = 0; i < n; i++) {
        for (int t = 0; t < r; t++) out[i][t] = (double)A[(size_t)i * (size_t)k + t];
    }
    return out;
}
