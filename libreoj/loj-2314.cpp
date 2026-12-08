// loj-2314 「NOIP2017」小凯的疑惑
// 题意：a,b 互素，各面值硬币无限多，求不能用 a,b 非负组合支付的最大价值。
// 结论（赛瓦维斯特定理）：最大不可表示数 = a*b - a - b。
// a,b <= 1e9，用 long long 计算。
#include <cstdio>
int main() {
    long long a, b;
    scanf("%lld %lld", &a, &b);
    printf("%lld\n", a * b - a - b);
    return 0;
}
