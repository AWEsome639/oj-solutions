// P1634 禽兽的传染病：每轮每个已感染者传染 x 个 ⇒ 总数 = (x+1)^n
// x=0 时永远是 1（不再传染）；x>=1 时答案在 64 位内 ⇒ n 必 <= 64，循环天然很短
#include <cstdio>
typedef unsigned long long ull;
int main() {
    ull x, n;
    if (scanf("%llu %llu", &x, &n) != 2) return 0;
    if (x == 0) { printf("1\n"); return 0; }
    ull total = 1;
    for (ull i = 0; i < n && i < 70; ++i) total *= (x + 1);
    printf("%llu\n", total);
    return 0;
}
