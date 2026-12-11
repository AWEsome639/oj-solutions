#include <cstdio>

const unsigned long long MOD = 998244353ULL;

unsigned long long power(unsigned long long b, unsigned long long e) {
    unsigned long long r = 1;
    b %= MOD;
    while (e) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    unsigned long long n;
    if (scanf("%llu", &n) != 1) return 0;
    if (n == 0) {
        puts("1");
        return 0;
    }
    if (n <= 4) {
        printf("%llu\n", n % MOD);
        return 0;
    }
    unsigned long long ans;
    if (n % 3 == 0) ans = power(3, n / 3);
    else if (n % 3 == 1) ans = 4 * power(3, (n - 4) / 3) % MOD;
    else ans = 2 * power(3, (n - 2) / 3) % MOD;
    printf("%llu\n", ans);
    return 0;
}
