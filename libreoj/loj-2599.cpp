// LOJ 2599 「NOIP2011」计算系数
// 二项式定理：(ax+by)^k 中 x^n y^m 项 = C(k,n) * a^n * b^m（n+m=k）。
// 模 10007（质数）。k <= 1000 < 10007，阶乘法求组合数不会出现 0 因子，
// 逆元用费马小定理快速幂。复杂度 O(k + log k)。
#include <cstdio>

static const long long MOD = 10007;

static long long powmod(long long a, long long e) {
    a %= MOD;
    if (a < 0) a += MOD;
    long long r = 1 % MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    long long a, b, k, n, m;
    if (scanf("%lld %lld %lld %lld %lld", &a, &b, &k, &n, &m) != 5) return 0;

    // C(k, n) mod MOD
    long long comb = 1;
    for (long long i = 1; i <= n; ++i) {
        comb = comb * ((k - n + i) % MOD) % MOD;    // 连乘 (k-n+1 .. k)
        comb = comb * powmod(i, MOD - 2) % MOD;     // 除 i
    }

    long long ans = comb * powmod(a, n) % MOD * powmod(b, m) % MOD;
    printf("%lld\n", ans);
    return 0;
}
