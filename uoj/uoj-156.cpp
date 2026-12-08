// UOJ #156 【清华集训2015】恐怖的奴隶主
//   u_i = a + b/u_{i-1} + c/(u_{i-1}u_{i-2}),   x^3 = a x^2 + b x + c 有三互异正整数根
//
// 模型: 令 u_i = T_{i+1}/T_i  =>  T_{i+1} = a T_i + b T_{i-1} + c T_{i-2}
//       T_0 = 1, T_1 = u_0, T_2 = u_0*u_1   (整数 => T_i 恒为整数)
//       T_i = sum_r coef_r * r^i,  coef_r = num_r/den_r,
//       num_r = T_2 - (s+t)T_1 + s*t*T_0 = u0u1 - (s+t)u0 + st   (s,t 为另两根, 整数)
//       den_r = (r-s)(r-t)
//       => u_n = T_{n+1}/T_n
//
// 关键: 系数 num 必须【精确整数】判零(最大根系数可能恰为 0, 官方样例即如此),
//       且不能直接迭代(零系数根 = 数值不稳定的鞍点方向, 舍入误差按 alpha/R 放大)。
//       故: n 小时直接迭代, n 大时用闭式(以"系数非零的最大根" R 归一化, 其余项 |r/R|<1 收敛)。
//
// 标准 IO + main, main 只读 stdin。

#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>
#include <cstdint>

static const long long ITER_SMALL = 2;   // 小 n 直接迭代(舍入误差放大倍率 = (最大根/R)^n 尚可)

int main() {
    long long u0 = 0, u1 = 0, a = 0, b = 0, c = 0, n = 0;
    if (std::scanf("%lld %lld %lld %lld %lld %lld", &u0, &u1, &a, &b, &c, &n) != 6) return 0;

    if (n == 0) { std::printf("%.15f\n", (double)u0); return 0; }
    if (n == 1) { std::printf("%.15f\n", (double)u1); return 0; }

    if (n <= ITER_SMALL) {                       // ---- 小 n: 直接迭代 ----
        double p2 = (double)u0, p1 = (double)u1, cur = p1;
        for (long long i = 2; i <= n; ++i) {
            double d1 = p1, d2 = p2;
            if (d1 == 0.0) d1 = 1e-300;
            if (d2 == 0.0) d2 = 1e-300;
            cur = (double)a + (double)b / d1 + (double)c / (d1 * d2);
            p2 = p1; p1 = cur;
        }
        std::printf("%.15f\n", cur);
        return 0;
    }

    // ---- 大 n: 求根 + 精确系数 + 闭式 ----
    std::vector<long long> rts;
    for (long long d = 1; d * d <= c; ++d) {
        if (c % d != 0) continue;
        long long cand[2];
        cand[0] = d;
        cand[1] = c / d;
        for (int k = 0; k < 2; ++k) {
            long long r = cand[k];
            if (r * r * r - a * r * r - b * r - c == 0) {
                if (std::find(rts.begin(), rts.end(), r) == rts.end()) rts.push_back(r);
            }
        }
    }
    std::sort(rts.begin(), rts.end());
    std::reverse(rts.begin(), rts.end());        // 降序 r0 > r1 > r2

    if (rts.size() != 3) {                       // 兜底(题面保证三根): 退化为直接迭代
        double p2 = (double)u0, p1 = (double)u1, cur = p1;
        long long lim = (n < 300000 ? n : 300000);
        for (long long i = 2; i <= lim; ++i) {
            double d1 = p1, d2 = p2;
            if (d1 == 0.0) d1 = 1e-300;
            if (d2 == 0.0) d2 = 1e-300;
            cur = (double)a + (double)b / d1 + (double)c / (d1 * d2);
            p2 = p1; p1 = cur;
        }
        std::printf("%.15f\n", cur);
        return 0;
    }

    // 精确整数系数 num_r / den_r, 选"系数非零的最大根" R
    long long num[3], den[3];
    int iR = -1;
    for (int i = 0; i < 3; ++i) {
        long long s = rts[(i + 1) % 3], t = rts[(i + 2) % 3];
        num[i] = u0 * u1 - (s + t) * u0 + s * t;      // T2 - (s+t)T1 + st*T0
        den[i] = (rts[i] - s) * (rts[i] - t);
        if (iR < 0 && num[i] != 0) iR = i;
    }
    double R = (double)rts[iR];

    // u_n = R * (1 + sum_{r!=R} P_r rho_r^{n+1}) / (1 + sum_{r!=R} P_r rho_r^n)
    //   P_r = coef_r / coef_R,  rho_r = r / R  (|rho|<1)
    double sn = 1.0, sn1 = 1.0;
    for (int i = 0; i < 3; ++i) {
        if (i == iR || num[i] == 0) continue;   // 系数精确为 0 的根整项剔除(否则 0 * inf = nan)
        double P = ((double)num[i] / (double)den[i]) * ((double)den[iR] / (double)num[iR]);
        double rho = (double)rts[i] / R;
        double pn = std::pow(rho, (double)n);
        sn  += P * pn;
        sn1 += P * pn * rho;
    }
    double ans = R * (sn1 / sn);
    std::printf("%.15f\n", ans);
    return 0;
}
