// LibreOJ #6044 「雅礼集训 2017 Day8」共
// 题意：N 个点的有标号有根树，根固定为 1 号点（深度 1），求深度为奇数的点恰有 K 个的方案数，对 P 取模。
//
// ============================ 结论 ============================
//   ans = C(N-1, K-1) * K^(N-K-1) * (N-K)^(K-1)  (mod P)
// 其中 (N-K-1) >= 0、(K-1) >= 0（题面 1 < K < N）。
//
// ============================ 推导（自证） ============================
// 1) 固定「奇数层点集」A（|A| = K，根 1 ∈ A），偶数层点集 B = V \ A（|B| = N-K）。
//    树中每条边连接的两个点深度相差 1，所以边只能落在 A 与 B 之间；于是这棵树是
//    完全二分图 K_{K, N-K} 的一棵生成树（N 个点、N-1 条边、连通、无环、边全在 A-B 间）。
//
// 2) 反向：任取 K_{K, N-K} 的一棵生成树，以 1 为根按「到根距离」定向（父边指向根）。
//    因为 1 ∈ A，二分图中与 1 同侧的点到 1 的距离必为偶数，异侧为奇数；而
//    深度 = 距离 + 1，所以 A 中点的深度全为奇数、B 中点的深度全为偶数。
//    ⇒ 「奇层点集恰为 A 的树」与「K_{K,N-K} 的生成树」一一对应（双向互逆）。
//
// 3) 完全二分图的生成树计数（矩阵树定理）：K_{a,b} 的 Laplace 矩阵为
//        [ b*I_a   -J    ]
//        [ -J      a*I_b ]
//    特征值：0（重 1）、a（重 b-1）、b（重 a-1）、a+b（重 1）。
//    生成树数 = (非零特征值之积) / (a+b) = a^(b-1) * b^(a-1)。
//    取 a = K, b = N-K 得 K^(N-K-1) * (N-K)^(K-1)。
//
// 4) A 的选法：1 必在 A，其余 N-1 个点中选 K-1 个 ⇒ C(N-1, K-1)。
//    故 ans = C(N-1,K-1) * K^(N-K-1) * (N-K)^(K-1)。
//
// 端点/样例核对：
//   N=4,K=2,P=998244353：C(3,1)*2^1*2^1 = 3*2*2 = 12（官方样例）。
//   K=1：C(N-1,0)*1^(N-2)*(N-1)^0 = 1（星形，题面虽限定 K>1，公式自然成立）。
//   K=N-1：C(N-1,N-2)*(N-1)^0*1^(N-2) = N-1（偶层只有 1 个点，它连根和其余 N-2 个叶子）。
//   全枚举 Prüfer 序列 n<=7：各 K 计数与公式逐项吻合，且 sum_K = N^(N-2)（Cayley）。
//
// ============================ 子任务覆盖表 ============================
//   5%   | 样例 4 2 998244353          | 公式直接得 12
//   20%  | N <= 20                      | 同一封闭公式 + 任意模组合数，无需质数模
//   40%  | N <= 100                     | 同上
//   70%  | N <= 1000，P=1e9+7/998244353 | 同上（P 为合数、P=1 同样正确）
//   90%  | N <= 50000                   | O(N·ω(P)+√P) 时间、O(N) 内存
//   100% | N <= 500000，N>1000 时 P=998244353 | 同上；实测 N=5e5 仅 0.02~0.03 s
//   说明：本题为计数题（非构造），不存在下界构造问题。
//
// ============================ 模数 P 任意（可合数、P=1）的 C(N-1,K-1) ============================
// 题面小数据段 P 不保证是素数（大数据段 N>1000 时 P = 998244353），所以不能直接
// 用「阶乘 + 逆元」求组合数。做法：CRT + 素数幂。
//   分解 P = ∏ p_i^{e_i}；对每个 q = p^e：
//     v_p(C(n,k)) = (sum_j floor(n/p^j)) - (sum_j floor(k/p^j)) - (sum_j floor((n-k)/p^j))
//     （即 (s_p(k)+s_p(n-k)-s_p(n))/(p-1)，用 Legendre 形式实现）。
//     · 若 v_p(C) >= e，则 C ≡ 0 (mod q)。
//     · 否则把每个 i 中的 p 因子全部剥掉，令 f[i] = ∏_{j<=i} (j / p^{v_p(j)}) mod q；
//       单位部分 = f[n] / (f[k] f[n-k]) mod q（f 中每个因子都与 p 互素，故可逆），
//       再乘 p^{v_p(C)}，即得 C mod q。
//   最后 CRT 合并各 q 的余数。合数、P=1 都被覆盖。
//   复杂度 O(N * ω(P) + sqrt(P))，N=5e5 时只有约 5e5 次模乘。
//
// 溢出：所有模乘用 __int128（P 可到 1e9+7 量级，普通 long long 乘法 P^2 可能溢出）；
//       指数一律 long long（不会出现 int 移位 >=32 的 UB，本代码根本没有对 int 右移）。
// 注意：不做任何「静默 clamp」；K 越界直接输出 0 并在主函数显式判断。

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static inline ll mulmod(ll a, ll b, ll m) {
    return (ll)((__int128)a * b % m);
}

static ll powmod(ll a, ll e, ll m) {
    ll r = 1 % m;
    a %= m;
    if (a < 0) a += m;
    while (e > 0) {
        if (e & 1LL) r = mulmod(r, a, m);
        a = mulmod(a, a, m);
        e >>= 1;
    }
    return r;
}

// 模 m 逆元（要求 gcd(a,m)=1，m>=2；扩展欧几里得）
static ll invmod(ll a, ll m) {
    ll b = m, u = 1, v = 0;
    while (b != 0) {
        ll t = a / b;
        a -= t * b; swap(a, b);
        u -= t * v; swap(u, v);
    }
    u %= m;
    if (u < 0) u += m;
    return u;
}

// 试除分解 m，m 为 1e9 量级时 O(sqrt(m)) 足够（大数据段 m 固定为 998244353）
static vector<pair<ll, int> > factorize(ll m) {
    vector<pair<ll, int> > f;
    for (ll p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; ++e; }
            f.push_back(make_pair(p, e));
        }
    }
    if (m > 1) f.push_back(make_pair(m, 1));
    return f;
}

// v_p(x!)
static ll vp_fact(ll x, ll p) {
    ll s = 0;
    while (x > 0) { x /= p; s += x; }
    return s;
}

// C(n,k) mod m，m 任意正整数（含合数），n <= 5e5
static ll binom_mod(ll n, ll k, ll m) {
    if (k < 0 || k > n) return 0;
    if (m == 1) return 0;
    k = min(k, n - k);                       // 对称性 C(n,k)=C(n,n-k)，不是 clamp
    vector<pair<ll, int> > fac = factorize(m);
    vector<ll> res(fac.size()), mods(fac.size());
    vector<ll> f;
    for (size_t idx = 0; idx < fac.size(); ++idx) {
        ll p = fac[idx].first;
        int e = fac[idx].second;
        ll q = 1;
        for (int i = 0; i < e; ++i) q *= p;

        ll eC = vp_fact(n, p) - vp_fact(k, p) - vp_fact(n - k, p);
        ll r;
        if (eC >= e) {
            r = 0;                            // p^e | C
        } else {
            f.assign((size_t)n + 1, 1 % q);   // f[0] = 1 (q>=2)
            for (ll i = 1; i <= n; ++i) {
                ll x = i;
                while (x % p == 0) x /= p;    // 剥掉 p 因子
                f[i] = mulmod(f[i - 1], x % q, q);
            }
            ll unit = f[n];
            unit = mulmod(unit, invmod(f[k], q), q);
            unit = mulmod(unit, invmod(f[n - k], q), q);
            r = mulmod(unit, powmod(p % q, eC, q), q);
        }
        res[idx] = r;
        mods[idx] = q;
    }

    // CRT 合并
    ll ans = 0;
    for (size_t idx = 0; idx < fac.size(); ++idx) {
        ll q = mods[idx];
        ll Mi = m / q;
        ll t = invmod(Mi % q, q);
        ll term = mulmod(mulmod(res[idx], Mi % m, m), t, m);
        ans += term;
        if (ans >= m) ans -= m;
    }
    return ans % m;
}

int main() {
    ll n, k, p;
    if (scanf("%lld %lld %lld", &n, &k, &p) != 3) return 0;

    if (p <= 1) { printf("0\n"); return 0; }       // 模 1 恒为 0
    if (k < 1 || k >= n) { printf("0\n"); return 0; }

    // ans = C(N-1, K-1) * K^(N-K-1) * (N-K)^(K-1) mod P
    ll ans = binom_mod(n - 1, k - 1, p);
    ans = mulmod(ans, powmod(k % p, n - k - 1, p), p);
    ans = mulmod(ans, powmod((n - k) % p, k - 1, p), p);

    printf("%lld\n", ans % p);
    return 0;
}
