// LibreOJ #10196 「一本通 6.1 练习 3」越狱 / 原题 HNOI 2008
// 组合计数 + 快速幂
//   全部方案   : m^n
//   不越狱方案 : m * (m-1)^(n-1)   (1 号房任选, 之后每间与前一间不同)
//   答案       = m^n - m*(m-1)^(n-1)  (mod 100003, 结果取非负)
// 数据范围: 1 <= m <= 1e8, 1 <= n <= 1e12
// C++14, 无 C++17 设施
#include <cstdio>
#include <cstdint>

typedef long long ll;

static const ll MOD = 100003LL;

// 快速幂: base^exp mod MOD
ll power_mod(ll base, ll exp) {
    ll result = 1 % MOD;
    base %= MOD;
    if (base < 0) base += MOD;
    while (exp > 0) {
        if (exp & 1LL) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

int main() {
    ll m = 0, n = 0;
    if (std::scanf("%lld %lld", &m, &n) != 2) return 0;

    ll total = power_mod(m, n);                    // m^n
    ll safe  = (m % MOD) * power_mod(m - 1, n - 1) % MOD; // m*(m-1)^(n-1)
    ll ans   = (total - safe) % MOD;               // 可能为负
    if (ans < 0) ans += MOD;                       // 取非负

    std::printf("%lld\n", ans);
    return 0;
}
