// LibreOJ #10206 「一本通 6.3 练习 1」X-factor Chain
// 原题 POJ 3421
//
// 结论：设 x = Π p_i^{e_i}，E = Σ e_i，则
//   最大链长 L = E；满足最大长度的链数 C = E! / Π e_i!
// 证明见 loj10206_verify.md。
//
// 关键界限：x ≤ 2^20 ⇒ E ≤ log2 x ≤ 20，
//   20! = 2432902008176640000 < 2^63-1，故 long long 足够（不会溢出，也不需要大整数）。
//   答案为 0 当且仅当 x ≤ 1（无大于 1 的因子，空链长度 0、方案数 1），不做任何 clamp。

#include <bits/stdc++.h>
using namespace std;

int main() {
    // sqrt(2^20) = 1024：试除只需 1024 以内的素数
    const int LIM = 1024;
    vector<int> primes;
    for (int i = 2; i <= LIM; ++i) {
        bool isp = true;
        for (size_t j = 0; j < primes.size() && primes[j] * primes[j] <= i; ++j) {
            if (i % primes[j] == 0) { isp = false; break; }
        }
        if (isp) primes.push_back(i);
    }

    // 阶乘表：E ≤ 20，20! 仍在 long long 内
    long long fact[21];
    fact[0] = 1;
    for (int i = 1; i <= 20; ++i) fact[i] = fact[i - 1] * i;

    int x;
    while (scanf("%d", &x) == 1) {
        if (x <= 1) {            // 唯一无因子可用的情形：长度 0，空链算 1 种
            printf("0 1\n");
            continue;
        }
        int t = x;
        int sum = 0;             // E = Σ e_i，同时是链长
        long long den = 1;       // Π e_i!
        for (size_t i = 0; i < primes.size(); ++i) {
            int p = primes[i];
            if (p > t / p) break;   // 等价于 p*p > t，且不溢出
            if (t % p) continue;
            int e = 0;
            while (t % p == 0) { t /= p; ++e; }
            sum += e;
            den *= fact[e];
            if (t == 1) break;
        }
        if (t > 1) { sum += 1; }    // 剩余部分必为素数，指数 1
        printf("%d %lld\n", sum, fact[sum] / den);
    }
    return 0;
}
