// P5739 【深基7.例7】计算阶乘
// n<=12：用递归实现（不用循环），12! = 479001600 在 int 范围内，用 long long 更稳
#include <cstdio>

long long fact(int n) {
    if (n <= 1) return 1;
    return (long long)n * fact(n - 1);
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    printf("%lld\n", fact(n));
    return 0;
}
