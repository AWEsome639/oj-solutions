// LOJ #10237 「一本通 6.6 练习 8」礼物   (原题 BZOJ 2142)
// 提交形态：单文件，C++14，不依赖 std::gcd（C++17 起才有）
// 思路：多重组合数 + exLucas（阶乘去 p 因子）+ 中国剩余定理
//
// ============================================================================
// 一、组合公式（自己推）
//   有 n 件互不相同的礼物，第 i 个人拿 w_i 件；方案差异只在「谁拿到哪些礼物」。
//   先给第 1 个人从 n 件里挑 w_1 件：C(n, w_1)
//   再给第 2 个人从剩 n-w_1 件里挑 w_2 件：C(n-w_1, w_2)
//   ...
//   最后剩 r = n - Σw_i 件留在小 E 手上（不送人），这一堆不产生额外排列。
//   乘起来逐项相消：
//       ans = n! / ( w_1! w_2! ... w_m! * r! )        (r = n - Σw_i)
//   可行动条件：Σw_i ≤ n；否则输出 Impossible。
//   样例验证：n=4,m=2,w={1,2},r=1 → 4!/(1!2!1!) = 24/2 = 12 ✔（与题面 12 种一致）
//
// ============================================================================
// 二、P 不一定是质数 → 拆质幂 + CRT
//   设 P = ∏ p_i^{c_i}（不同质幂两两互质）。分别求 ans mod p_i^{c_i}，再 CRT 合并。
//
//   求 ans mod p^c：
//   令 e = v_p(ans)（ans 中 p 的指数），则 ans = p^e * u，p ∤ u。
//   e = v_p(n!) - Σ v_p(w_i!) - v_p(r!)，
//   其中 v_p(k!) = ⌊k/p⌋ + ⌊k/p²⌋ + ...      （Legendre 公式，逐层数 p 的倍数）
//   若 e ≥ c，则 p^c | ans，该质幂下答案就是 0。
//   否则要算 u mod p^c。定义
//       g(k) = ∏_{1≤j≤k, p∤j} j  (mod p^c)
//   把 k! 里的 p 的倍数单独剥出：
//       k! = p^{⌊k/p⌋} * ⌊k/p⌋! * g(k)
//   即 g(k) = k! / ( p^{⌊k/p⌋} * ⌊k/p⌋! )。递归展开：把 [1,k] 按长度 p^c 分块，
//   完整块里「非 p 倍数」的乘积恒等于 g(p^c) = pre[p^c]（pre 为前缀积表），
//   余下不足一块的用 pre[k mod p^c]，被 p 整除的那些数提出一个 p 后正好是 g(⌊k/p⌋)：
//       g(k) = pre[p^c]^{⌊k/p^c⌋} * pre[k mod p^c] * g(⌊k/p⌋)  (mod p^c)
//   于是 u ≡ g(n) * inv( g(r) * ∏ g(w_i) )  (mod p^c)，分母与 p 互质，必然可逆。
//   最后 ans ≡ u * p^e (mod p^c)。
//
//   注意：本代码把「e ≥ c → 0」作为短路；即使去掉这个短路，按公式乘 p^e 也会得到 0，
//   因为 p^e ≡ 0 (mod p^c)（e ≥ c）。所以它是**等价优化**，不是必要分支。
//
// ============================================================================
// 三、CRT 合并（模数两两互质）
//   已知 ans ≡ x (mod M)，新条件 ans ≡ a (mod m)，gcd(M,m)=1。
//   令 t ≡ (a - x) * M^{-1} (mod m)，则 ans = x + M*t 满足两式，取模 M*m。
//   M、m ≤ P，乘积用 __int128 中转，防止 long long 溢出。
//
// ============================================================================
// 四、逐约束覆盖表
//   | 约束/坑                                   | 处理位置                                        |
//   |-------------------------------------------|-------------------------------------------------|
//   | n ≤ 1e9，不能预处理 n!                    | gfac 递归 O(log n)，只预处理长度 p^c ≤ 1e5 的表 |
//   | m ≤ 5，w_i 可达 n                         | 可行性 Σw_i ≤ n，用 long long 累加              |
//   | P 任意合数（可含平方因子，如 12、8、9409）| 拆质幂 + CRT；每质幂单独算                      |
//   | 每个 p_i^{c_i} ≤ 1e5                      | pre 表长度 p^c+1 ≤ 100001，内存 <1MB            |
//   | P = 1                                     | 可行时答案 0（任何数模 1 为 0）                 |
//   | Σw_i > n                                  | 输出 Impossible（优先于模 1 的判断）            |
//   | r = n - Σw_i = 0                          | gfac(0)=1、v_p(0!)=0，天然正确                  |
//   | e ≥ c（答案被 p^c 整除）                  | 直接返回 0（等价优化，见上）                    |
//   | 大数乘法溢出（M*t、a*b）                  | mulmod 用 __int128；CRT 合成用 __int128         |
//   | p 因子 > 1e5 的 P                         | 约束保证不会出现；试除到 1e5 后余数 ≤1e5 视为质数|
//   | 移位 UB（int >> b, b≥32）                 | 全程不用移位做数值运算；只有 powmod 的 b>>=1    |
//   |                                           | （b 是 long long，移位量恒为 1，安全）          |
//
// 复杂度：分解 P 试除 O(1e5)；每个质幂 O(p^c + log_{p} n * log(p^c))；
//        质幂个数 t ≤ 15（P ≤ 1e18 时）。整体远低于 1s。
// ============================================================================

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

static ll mulmod(ll a, ll b, ll m) {
    // m ≥ 1；a,b ∈ [0,m) 时乘积可达 1e18 量级，用 __int128 中转
    return (ll)((lll)(a % m) * (b % m) % (lll)m);
}

static ll powmod(ll a, ll b, ll m) {
    if (m <= 1) return 0;              // 模 1 恒 0
    ll r = 1 % m;
    a %= m;
    if (a < 0) a += m;
    while (b > 0) {
        if (b & 1LL) r = mulmod(r, a, m);
        a = mulmod(a, a, m);
        b >>= 1;                       // 移位量恒为 1，不构成移位 UB
    }
    return r;
}

static ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll d = exgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return d;
}

// gcd(a,m) = 1 时的模逆
static ll modinv(ll a, ll m) {
    ll x, y;
    exgcd(a % m, m, x, y);
    x %= m;
    if (x < 0) x += m;
    return x;
}

// Legendre：v_p(n!) = Σ_{k≥1} ⌊n/p^k⌋
static ll vp_fact(ll n, ll p) {
    ll s = 0;
    while (n > 0) { n /= p; s += n; }
    return s;
}

// g(k) = ∏_{1≤j≤k, p∤j} j (mod pk)，pk = p^c
// 递归式：g(k) = pre[pk]^{⌊k/pk⌋} * pre[k%pk] * g(⌊k/p⌋)
static ll gfac(ll n, ll p, ll pk, const vector<ll> &pre) {
    if (n == 0) return 1 % pk;
    ll res = powmod(pre[pk], n / pk, pk);
    res = mulmod(res, pre[n % pk], pk);
    res = mulmod(res, gfac(n / p, p, pk, pre), pk);
    return res;
}

// 求 ans mod p^c，ans = n!/(w_1!...w_m! r!)
static ll residue_mod_prime_power(ll n, const vector<ll> &w, ll p, ll c, ll pk) {
    vector<ll> pre(pk + 1, 1 % pk);
    for (ll i = 1; i <= pk; ++i) {
        pre[i] = pre[i - 1];
        if (i % p != 0) pre[i] = mulmod(pre[i], i % pk, pk);
    }
    ll W = 0;
    for (size_t i = 0; i < w.size(); ++i) W += w[i];
    ll r = n - W;

    ll e = vp_fact(n, p) - vp_fact(r, p);
    for (size_t i = 0; i < w.size(); ++i) e -= vp_fact(w[i], p);
    if (e >= c) return 0;              // p^c | ans

    ll num = gfac(n, p, pk, pre);
    ll den = gfac(r, p, pk, pre);
    for (size_t i = 0; i < w.size(); ++i) {
        den = mulmod(den, gfac(w[i], p, pk, pre), pk);
    }
    ll u = mulmod(num, modinv(den, pk), pk);      // den 与 p 互质，可逆
    return mulmod(u, powmod(p, e, pk), pk);       // 乘回 p^e
}

// CRT：ans ≡ x (mod M) 且 ans ≡ a (mod m)，gcd(M,m)=1
static ll crt_merge(ll x, ll M, ll a, ll m) {
    ll d = ((a - x) % m + m) % m;                 // (a - x) mod m
    ll t = mulmod(d, modinv(M % m, m), m);
    lll r = (lll)x + (lll)M * t;                  // 0 ≤ r < M*m
    return (ll)r;
}

int main() {
    ll P;
    if (scanf("%lld", &P) != 1) return 0;
    ll n, m;
    if (scanf("%lld %lld", &n, &m) != 2) return 0;
    vector<ll> w((size_t)m, 0);
    ll W = 0;
    for (ll i = 0; i < m; ++i) {
        if (scanf("%lld", &w[(size_t)i]) != 1) return 0;
        W += w[(size_t)i];
    }

    // 不可行：礼物不够分
    if (W > n) { printf("Impossible\n"); return 0; }

    // P = 1：模 1 恒 0（可行性判断已在上面做完）
    if (P == 1) { printf("0\n"); return 0; }

    // 分解 P = ∏ p^c，试除到 1e5（约束保证每个质因子 p ≤ 1e5）
    vector<ll> ps, cs, pks;
    ll rem = P;
    for (ll p = 2; p <= 100000 && p * p <= rem; ++p) {
        if (rem % p != 0) continue;
        ll c = 0, pk = 1;
        while (rem % p == 0) { rem /= p; ++c; pk *= p; }
        ps.push_back(p); cs.push_back(c); pks.push_back(pk);
    }
    if (rem > 1) {                    // 剩下的必为质数，且（约束下）≤ 1e5
        ps.push_back(rem); cs.push_back(1); pks.push_back(rem);
    }

    // 逐质幂求解 + CRT
    ll x = 0, M = 1;
    for (size_t i = 0; i < ps.size(); ++i) {
        ll a = residue_mod_prime_power(n, w, ps[i], cs[i], pks[i]);
        if (i == 0) { x = a; M = pks[i]; }
        else { x = crt_merge(x, M, a, pks[i]); M *= pks[i]; }
    }
    x %= P;
    if (x < 0) x += P;
    printf("%lld\n", x);
    return 0;
}
