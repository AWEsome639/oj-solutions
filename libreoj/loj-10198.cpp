// LOJ 10198 「一本通 6.2 练习 1」质因数分解 (NOIP 2012 普及组)
// n = p*q（p<q 均为质数），从小到大试除，找到的最小因子即 p，较大者为 n/p
#include <cstdio>
using namespace std;

int main() {
    long long n;
    if (scanf("%lld", &n) != 1) return 0;
    long long p = 0;
    for (long long i = 2; i * i <= n; i++) {
        if (n % i == 0) { p = i; break; }
    }
    if (p == 0) p = n;  // 理论上不会发生（n 为两个不同质数之积）
    printf("%lld\n", n / p);
    return 0;
}
