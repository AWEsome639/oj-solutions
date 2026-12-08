// LOJ #170 阶乘 mod 大质数：直接逐个相乘（正确但 O(n)，大数据会超时）
#include <cstdio>
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    const long long P = 1000391835649LL;
    while (T--) {
        long long n;
        scanf("%lld", &n);
        long long r = 1;
        for (long long i = 2; i <= n; i++) r = (long long)((__int128)r * i % P);
        printf("%lld\n", r);
    }
    return 0;
}
