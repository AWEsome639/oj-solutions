// LOJ-6161 「美团 CodeM 初赛 Round A」倒水
// 题意：大缸水 (温度 T, 体积 C)，n 杯水 (t_i, c_i)。把缸里的水倒入杯中，使 n 杯水温度相同，
//       求可行的最高温度（保留 4 位小数）；不可能输出 Impossible。体积可任意分，总用量 ≤ C。
// 做法：设目标温度 x，杯 i 能凑到 x 当且仅当 t_i == x，或 t_i 与 T 分居 x 两侧
//       （此时需倒入 y_i = c_i*|x-t_i| / |T-x| 升）。于是：
//       ① T > 所有 t_i：x 只能落在 [max(t), T)，用水量随 x 单调增，
//          x* = (Σc_i t_i + C*T)/(C + Σc_i) 即使 Σy = C 的位置；x* ≥ max(t) 时答案取 x*；
//       ② T < 所有 t_i：x 只能落在 (T, min(t)]，x = min(t) 用水量最小，够则答 min(t)；
//       ③ 其余（含全等于 T）：只有全部 t_i == T 才可行，答案 T。
#include <cstdio>

typedef long long ll;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    ll T, C;
    scanf("%lld %lld", &T, &C);
    ll sumC = 0, sumCT = 0;
    ll mn = (ll)4e18, mx = -(ll)4e18;
    bool allEqT = true;
    for (int i = 0; i < n; i++) {
        ll t, c;
        scanf("%lld %lld", &t, &c);
        if (c == 0) continue;          // 空杯：无所谓温度，不产生约束
        sumC += c; sumCT += t * c;
        if (t < mn) mn = t;
        if (t > mx) mx = t;
        if (t != T) allEqT = false;
    }
    if (sumC == 0) {                   // 没有实体积水：倒任意水都能到 T
        printf("Possible\n%.4f\n", (double)T);
        return 0;
    }
    if (allEqT) {
        printf("Possible\n%.4f\n", (double)T);
        return 0;
    }
    if (T > mx) {
        // 答案 x* = (sumCT + C*T) / (C + sumC)，需 x* >= mx
        long double num = (long double)sumCT + (long double)C * (long double)T;
        long double den = (long double)C + (long double)sumC;
        long double x = num / den;
        if (x < (long double)mx - 1e-18L) {
            printf("Impossible\n");
        } else {
            if (x < (long double)mx) x = (long double)mx;
            printf("Possible\n%.4f\n", (double)x);
        }
        return 0;
    }
    if (T < mn) {
        // 最高只能到 min(t)；用水量 sum c_i*(t_i - mn)/(mn - T)
        long double need = 0.0L;
        long double den = (long double)mn - (long double)T;
        // 重新扫一遍需求（前面只统计了汇总值，这里直接读不了，改用展开式：sumCT - mn*sumC）
        need = ((long double)sumCT - (long double)mn * (long double)sumC) / den;
        if (need <= (long double)C + 1e-12L) {
            printf("Possible\n%.4f\n", (double)mn);
        } else {
            printf("Impossible\n");
        }
        return 0;
    }
    printf("Impossible\n");
    return 0;
}
