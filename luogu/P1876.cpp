// P1876 开灯：灯 k 被翻转「k 的约数个数」次；亮 ⇔ d(k) 为奇数 ⇔ k 是完全平方数
#include <cstdio>
int main() {
    long long n;
    if (scanf("%lld", &n) != 1) return 0;
    int first = 1;
    for (long long i = 1; i * i <= n; ++i) {
        if (!first) printf(" ");
        printf("%lld", i * i);
        first = 0;
    }
    printf("\n");
    return 0;
}
