// UOJ #273 【清华集训2016】你的生命已如风中残烛
// 答案 = m! / (m - n + 1)  (mod 998244353), m = sum w_i
// 多源环引理 / Raney 型结论：胜局数只依赖 m 与 n，与 w_i 的具体分布无关。
// 约束：n <= 40, w_i <= 1e5 => m <= 4e6 < MOD，故分母 (m-n+1) 在模意义下非零。
#include <cstdio>

static const long long MOD = 998244353LL;

long long power(long long base, long long exp) {
    base %= MOD;
    long long result = 1;
    while (exp > 0) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    long long sum = 0;
    for (int i = 0; i < n; ++i) {
        int w = 0;
        if (scanf("%d", &w) != 1) return 0;
        sum += w;
    }
    long long m = sum;

    long long fact = 1;
    for (long long i = 2; i <= m; ++i) fact = fact * i % MOD;

    long long denom = m - n + 1;
    long long ans = fact * power(denom, MOD - 2) % MOD;
    printf("%lld\n", ans);
    return 0;
}
