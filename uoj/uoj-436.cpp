// UOJ #436 【NOIP2018】铺设道路
// 提交形态：标准输出（非交互、无 SPJ、无 grader），直接交本文件。
// 做法：答案 = d[1] + sum_{i=2..n} max(0, d[i] - d[i-1])
// 即每个位置只需补上比左边多出来的那部分高度。
#include <cstdio>

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    long long ans = 0;
    int prev = 0;
    for (int i = 0; i < n; ++i) {
        int d;
        if (scanf("%d", &d) != 1) return 0;
        if (d > prev) ans += (long long)(d - prev);
        prev = d;
    }
    printf("%lld\n", ans);
    return 0;
}
