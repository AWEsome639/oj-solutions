// LOJ #6519 魔力环
// 题意：用 n 个珠子（m 黑、n-m 白）串成环，旋转视为同一种，
//       环上不得出现长度 > k 的连续黑段。求方案数 mod 998244353。
//
// ===== 推导（自己证，不抄结论）=====
// 1) Burnside：答案 = 1/n * Σ_{i=0}^{n-1} |Fix(rot_i)|，rot_i 为左移 i 位。
// 2) 设 g = gcd(n,i)，L = n/g。rot_i 生成的子群 = {0,g,2g,...} mod n，
//    轨道（循环节）就是 mod g 的剩余类，共 g 条、每条长 L。
//    故 Fix(rot_i) = 所有「以 g 为周期的着色」：位置 j 与 j+g 同色。
//    于是黑珠总数 = L * (基块 c_0..c_{g-1} 里的黑数)，记 b = m/L；
//    必须 L | m，否则 Fix 为空。gcd(n,i)=g 的 i 个数 = φ(n/g)=φ(L)。
// 3) 关键是算 f(g,b) = 「长度 g、恰有 b 个 1 的二进制串 c_0..c_{g-1}
//    （位置有标号，即线性串）」中，把它按周期 L 重复成 n 长环后，
//    循环意义下最长连续 1 段 ≤ k 的个数。分三种情形：
//      b = 0：1 种（全白）。
//      b = g：基块全黑 ⇒ n 长环整圈全黑，唯一一段长度 = n，
//             合法 ⟺ n ≤ k。（注意不是 g ≤ k！）
//      0 < b < g：基块里至少有 1 个 0（令 z = g-b ≥ 1 个 0）。
//        把 L 份基块首尾拼成环后，1 的极大段恰好等于「基块看成一个
//        g 长环」里的极大段（跨份的段正好对应基块里绕回合并的那段，
//        没有额外合并），所以约束等价于 g 长环上的循环连续段 ≤ k。
//        固定一个 0 当锚点，环被这个 0 之后的 z 个空隙切开，
//        第 t 个空隙放 a_t 个 1，0 ≤ a_t ≤ k，Σ a_t = b。
//        数「(串, 选中的锚点 0)」对子：每个串有 z 个 0 可选，共 z*S 对；
//        另一方面每个空隙向量 + 锚点所在的 g 个位置之一给出一个串，
//        共 g*N 对（N = 空隙向量数）。故 z*S = g*N ⇒ S = (g/z)*N。
//        N 用容斥：先放开上界 C(b+z-1, z-1)，再扣掉 a_t ≥ k+1 的：
//        N = Σ_j (-1)^j C(z,j) * C(b - j(k+1) + z - 1, z - 1)。
// 4) 答案 = 1/n * Σ_{g|n, (n/g)|m} φ(n/g) * f(g, m/(n/g)) mod p。
//    因 p = 998244353 > n，n 与 z 的逆元都存在，不会出现非法除法。
//
// 复杂度：枚举因子 O(n)；每个因子做一次容斥，项数 b/(k+1)+1。
//         最坏 n=1e5,k=1 时 Σ b/(k+1) ≤ m/2 ≤ 5e4，总体 O(n + m/k * d(n))
//         量级 1e6 内；实际远小于此。
//
// 边界：k ≥ n 时约束自动满足（b=g 分支返回 1，其余空隙上界失效）；
//       m=0 时全部分支 b=0，Σφ = n，答案 1；k=0（题面写"非负"）时
//       容斥自然给出 b>0 全 0、b=0 为 1，无需特判。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 998244353;
const int MAXN = 100010;   // n ≤ 1e5，组合数最大上标 ≤ n+5，留余量

static ll modpow(ll a, ll e) {
    a %= MOD;
    ll r = 1;
    while (e > 0) {
        if (e & 1LL) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int n, m, k;
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;

    // 组合数上界：C(b+z-1, z-1) 的最大上标 = g-1 ≤ n-1；留一点余量。
    // n ≤ 1e5（题面数据范围），静态数组足够，避免任何下标符号转换。
    static ll fact[MAXN], invfact[MAXN];
    int mx = n + 5;
    fact[0] = 1;
    for (int i = 1; i <= mx; i++) fact[i] = fact[i - 1] * (ll)i % MOD;
    invfact[mx] = modpow(fact[mx], MOD - 2);
    for (int i = mx; i >= 1; i--) invfact[i - 1] = invfact[i] * (ll)i % MOD;

    auto C = [&](ll nn, int kk) -> ll {
        if (nn < 0 || kk < 0 || nn < kk || nn > mx) return 0;
        int t = (int)nn;
        return fact[t] * invfact[kk] % MOD * invfact[t - kk] % MOD;
    };

    auto phi = [](int x) -> ll {
        ll r = x;
        for (int p = 2; (ll)p * p <= x; p++) {
            if (x % p == 0) {
                r = r / p * (p - 1);
                while (x % p == 0) x /= p;
            }
        }
        if (x > 1) r = r / x * (x - 1);
        return r;
    };

    ll sum = 0;
    for (int g = 1; g <= n; g++) {
        if (n % g != 0) continue;
        int L = n / g;              // 循环节长度（周期份数）
        if (m % L != 0) continue;   // L ∤ m ⇒ Fix(rot_i) 为空
        int b = m / L;              // 基块里黑珠数，0 ≤ b ≤ g
        ll f;
        if (b == 0) {
            f = 1;
        } else if (b == g) {
            // 基块全黑 ⇒ n 长环整圈全黑，连续段长 = n
            f = (n <= k) ? 1 : 0;
        } else {
            int z = g - b;                       // 0 的个数，≥ 1
            int jmax = b / (k + 1);              // 上界被突破的次数上限
            ll N = 0;
            for (int j = 0; j <= jmax; j++) {
                ll term = C(z, j) * C(b - (ll)j * (k + 1) + z - 1, z - 1) % MOD;
                if (j & 1) N = (N - term + MOD) % MOD;
                else       N = (N + term) % MOD;
            }
            // S = (g/z) * N；模意义下用 z 的逆元
            f = (ll)g % MOD * modpow(z, MOD - 2) % MOD * N % MOD;
        }
        sum = (sum + phi(L) % MOD * f) % MOD;
    }

    ll ans = sum * modpow(n, MOD - 2) % MOD;
    printf("%lld\n", ans);
    return 0;
}
