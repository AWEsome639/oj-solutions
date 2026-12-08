// LOJ #10202 「一本通 6.2 练习 5」樱花
// 题意：求 1/x + 1/y = 1/n! 的正整数解 (x,y) 的对数，答案 mod 1e9+7。
//
// 推导：去分母得 n!(x + y) = xy，即 xy - n!x - n!y = 0，
// 两边加 (n!)^2 得 (x - n!)(y - n!) = (n!)^2。
// 令 u = x - n!, v = y - n!，则 u,v 为正整数（x>n! 与 y>n!），
// 于是解数 = (n!)^2 的正因子个数 = d((n!)^2)。
//
// 由勒让德公式 v_p(n!) = sum_{k>=1} floor(n / p^k)，
// 得 d((n!)^2) = prod_{p <= n} (2 * v_p(n!) + 1)。
//
// 复杂度：线性筛 O(n) 时间，O(n) 内存；n <= 1e6。

#include <cstddef>
#include <cstdio>
#include <vector>

static const long long MOD = 1000000007LL;

int main() {
    int n = 0;
    if (std::scanf("%d", &n) != 1) return 0;

    // 1! = 1，x=y=2 是唯一解，答案 1；n=0 同理（不在约束内，兜底）。
    if (n < 2) {
        std::printf("1");
        return 0;
    }

    // 线性筛出 [2, n] 内所有质数
    std::vector<int> primes;
    primes.reserve(n / 10 + 8);
    std::vector<char> composite(static_cast<std::size_t>(n) + 1, 0);
    for (int i = 2; i <= n; ++i) {
        if (!composite[static_cast<std::size_t>(i)]) primes.push_back(i);
        for (std::size_t j = 0; j < primes.size(); ++j) {
            long long v = static_cast<long long>(i) * primes[j];
            if (v > n) break;
            composite[static_cast<std::size_t>(v)] = 1;
            if (i % primes[j] == 0) break;
        }
    }

    long long ans = 1;
    for (std::size_t k = 0; k < primes.size(); ++k) {
        const long long p = primes[k];
        long long e = 0;
        long long q = p;
        while (q <= n) {
            e += n / q;
            if (q > n / p) break;  // 防止 q *= p 溢出
            q *= p;
        }
        ans = ans * ((2 * e + 1) % MOD) % MOD;
    }

    std::printf("%lld", ans);
    return 0;
}
