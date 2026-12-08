// LOJ #6677  EntropyIncreaser 与菱形计数
//
// 题面：边长为 a,b,c 的正六边形（三组对边分别贴着等边三角形网格的三条方向），
//       求用菱形（= 两个共边的单位三角形）铺满的方案数，模 998244353。
//       1 <= a,b,c <= 10^6，时限 1 s，内存 512 MB。
//       模数 998244353 = 119*2^23+1 是素数，且所有用到的阶乘下标 <= a+b+c-1 <= 3*10^6 < p，
//       所以阶乘全部可逆、可以放心用费马小定理求逆元。
//
// 推导（MacMahon 盒子公式）：
//   菱形铺法 <=> a x b x c 盒子里的平面分拆，计数
//       P = prod_{i=1..a} prod_{j=1..b} prod_{k=1..c} (i+j+k-1)/(i+j+k-2)
//   先对 k 望远镜：prod_{k=1..c} (i+j+k-1)/(i+j+k-2) = (i+j+c-1)/(i+j-1)
//      => P = prod_{i=1..a} prod_{j=1..b} (i+j+c-1)/(i+j-1)
//   再对 j 逐项展开（都是上升阶乘）：
//      prod_{j=1..b} (i+c-1+j) = (i+b+c-1)!/(i+c-1)!
//      prod_{j=1..b} (i-1+j)   = (i+b-1)!  /(i-1)!
//      => P = prod_{i=1..a} [ (i+b+c-1)! (i-1)! ] / [ (i+b-1)! (i+c-1)! ]
//   于是 O(a+b+c) 预处理阶乘 + O(min) 次循环，一次模逆即可。
//   （a,b,c 完全对称；把最小的那个放到 i 上可少跑几轮。）
//
// 校验：a=b=c=2 -> 20（题面样例 1）；2 3 3 -> 175（样例 2）。

#include <cstdio>
#include <vector>

static const int MOD = 998244353;  // 素数

// 快速幂：b^e mod MOD
static int mod_pow(long long b, long long e) {
    long long r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1LL) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return (int)r;
}

int main() {
    long long a = 0, b = 0, c = 0;
    if (std::scanf("%lld %lld %lld", &a, &b, &c) != 3) return 0;

    // 把最小的边长放到 a 上，循环次数最少（结果与顺序无关）
    if (a > b) { long long t = a; a = b; b = t; }
    if (a > c) { long long t = a; a = c; c = t; }
    if (b > c) { long long t = b; b = c; c = t; }

    // 需要 (a+b+c-1)!，开 a+b+c 即可
    long long n = a + b + c;
    std::vector<int> fact((size_t)n + 1);
    fact[0] = 1;
    for (long long i = 1; i <= n; ++i)
        fact[i] = (int)((long long)fact[i - 1] * i % MOD);

    long long num = 1, den = 1;
    for (long long i = 1; i <= a; ++i) {
        num = num * fact[i + b + c - 1] % MOD;  // (i+b+c-1)!
        num = num * fact[i - 1] % MOD;          // (i-1)!
        den = den * fact[i + b - 1] % MOD;      // (i+b-1)!
        den = den * fact[i + c - 1] % MOD;      // (i+c-1)!
    }

    // p 为素数，分母不可能为 0（所有阶乘下标严格小于 p）
    long long ans = num * mod_pow(den, MOD - 2) % MOD;
    std::printf("%lld\n", ans);
    return 0;
}
