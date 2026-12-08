// LOJ #6406 「ICPC World Finals 2018」绿宝石之岛
//
// ===== 结论 1：终态分布 =====
// 第 t 晚开始时有 n+t-1 颗宝石，任一颗被选中的概率都是 1/(n+t-1)，
// 故长度 d 的选择序列总数 = n(n+1)...(n+d-1) = (n+d-1)!/(n-1)!，且每条等概率。
// 对带标号的终态 (a_1,...,a_n)（a_i>=1, sum a_i = n+d）：
//   · 第 i 个人自己的 a_i 颗宝石，内部劈裂顺序数 = 1*2*...*a_i（每次在该人当时的
//     1,2,...,a_i 颗里挑一颗） = a_i!；
//   · 各人劈裂序列的交错方式数 = d!/prod a_i!。
//   故该终态的历史数 = prod a_i! * d!/prod a_i! = d!，与终态无关。
// 于是全部 C(n+d-1, n-1) 个有序正整数分拆等概率。令 b_i = a_i - 1，
// 则 (b_1..b_n) 在「d 的弱分拆」上均匀分布。
//
// ===== 结论 2：前 r 大的层级恒等式 =====
// 对任意非负 x_1..x_n：sum_{top r} x = sum_{t>=1} min(r, |{i : x_i >= t}|)。
// 因为每个 x 贡献 sum_t [x >= t]，每一层最多取 r 个。
// 又 a_i = b_i + 1 只给每个前 r 名加 1，故 sum_{top r} a = r + sum_{top r} b。
//
// ===== 结论 3：按层计数的 DP =====
// 把弱分拆 b 的「层集」S_t = {i : b_i >= t} 建出来：S_1 ⊇ S_2 ⊇ ... ，
// 每个 b 与这串嵌套子集一一对应。分层从下往上放：状态 (i, j) = 已放 i 个增量、
// 当前层（并列最大值的那些居民）有 j 人；本层取 k<=j 人各 +1，方案数 C(j,k)，
// 新状态 (i+k, k)；本层对答案贡献 min(r,k)。
// 于是 f[i][j] = 方案数，g[i][j] = 所有方案的 sum_layers min(r,k) 之和；
// 终点 i=d 对 j 求和，G/F 即 E[sum_{top r} b]，答案 = r + G/F。
// 所有权重非负、无容斥相减，数值稳定。
// 复杂度 O(d * n^2 / 常数) <= 1.25e8 次乘加，n,d<=500 可过。

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, d, r;
    if (scanf("%d %d %d", &n, &d, &r) != 3) return 1;

    // C[j][k]，j,k <= n
    static double C[505][505];
    C[0][0] = 1.0;
    for (int i = 1; i <= n; ++i) {
        C[i][0] = 1.0;
        for (int j = 1; j <= i; ++j) C[i][j] = C[i - 1][j] + C[i - 1][j - 1];
    }

    static double f[505][505], g[505][505];
    f[0][n] = 1.0;  // 初始：n 人并列 0 颗

    for (int i = 0; i < d; ++i) {
        const int rem = d - i;
        for (int j = 1; j <= n; ++j) {
            const double fj = f[i][j];
            if (fj == 0.0 && g[i][j] == 0.0) continue;
            const int kmax = (j < rem ? j : rem);
            const double gj = g[i][j];
            for (int k = 1; k <= kmax; ++k) {
                const double w = C[j][k];
                f[i + k][k] += fj * w;
                g[i + k][k] += (gj + (double)(r < k ? r : k) * fj) * w;
            }
        }
    }

    double F = 0.0, G = 0.0;
    for (int j = 1; j <= n; ++j) {
        F += f[d][j];
        G += g[d][j];
    }
    printf("%.10f\n", G / F + (double)r);
    return 0;
}
