// P1426 小鱼会有危险吗
// 每秒游的距离：第 1 秒 7 米，之后每秒为前一秒的 98%（总路程收敛到 350）
// 探测器在 s 处，范围 [s-x, s+x]
// 判据（与评测口径一致）：
//   先让小鱼游到「首次位置 >= s-x」（即进入范围），再看它能否在**下一秒**就游出 s+x
//   —— 注意：若 s-x <= 0（一开始就在范围内），循环不执行，pos=0，v=7，
//      即「从起点算起的一秒内能否出去」，而不是「从第一秒末算起」。
#include <cstdio>
int main() {
    double s, x;
    if (scanf("%lf %lf", &s, &x) != 2) return 0;
    double pos = 0, v = 7;
    int guard = 0;
    while (pos < s - x) {
        pos += v; v *= 0.98;
        if (++guard > 2000) { printf("n\n"); return 0; }   // 总路程收敛到 350，到不了
    }
    printf("%s\n", (pos + v > s + x) ? "n" : "y");
    return 0;
}
