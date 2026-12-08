// LOJ 2608 「NOIP2013」转圈游戏
// 每轮所有人都沿顺时针跳 m 个位置，故 10^k 轮后 x 号的位置 = (x + 10^k * m) mod n。
// 只需计算 10^k mod n（快速幂），k 到 1e9。复杂度 O(log k)。
#include <cstdio>

int main() {
    long long n, m, k, x;
    if (scanf("%lld %lld %lld %lld", &n, &m, &k, &x) != 4) return 0;
    long long e = 1 % n, base = 10 % n;      // 10^k mod n
    while (k > 0) {
        if (k & 1) e = e * base % n;
        base = base * base % n;
        k >>= 1;
    }
    long long ans = (x + e * (m % n)) % n;
    printf("%lld\n", ans);
    return 0;
}
