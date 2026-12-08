// LOJ #2531 「CQOI2018」破解 D-H 协议
// 题意：给定素数 P 与模 P 的原根 g；n 次询问 (A,B)，满足 A=g^a, B=g^b (mod P)，
//       求 K = g^(ab) mod P。约束 2<=A,B<P<2^31，2<=g<20，1<=n<=20。
//
// 算法：BSGS 求一次离散对数 + 快速幂。
//
// [推导与正确性]
// 1) 只需求出 x 使 g^x ≡ A (mod P)，则 K ≡ B^x：
//    A=g^a ⇒ x≡a (mod P-1)（ord(g)=P-1，g 是原根）；
//    又 B^(P-1)≡1（Fermat，B∈[2,P-1] 不被 P 整除），故 B^x≡B^a≡g^(ab)。
//    所以不必求"最小"的 a，任何合法指数都给出同一个 K。
// 2) 令 m=ceil(sqrt(P-1))。对 0<=a<=P-2 写 a=i*m+j（0<=j<m，i=floor(a/m)）。
//    因 m^2>=P-1>P-2>=a，有 i*m<=a<m^2 ⇒ i<m，即枚举 i=0..m-1 必覆盖。
//    g^(i*m+j)≡A ⇔ A*(g^(-m))^i≡g^j。
//    预处理 baby 表 {g^j : j∈[0,m)}；cur 从 A 起每步乘 g^(-m)，第 i 次查表命中 j 即 a=i*m+j。
// 3) 前 m 个 g^j 互不相同：若 g^(j1)=g^(j2)（0<=j1<j2<m）且 j1≠j2，
//    则 ord(g)=P-1 | (j2-j1) < m <= P-1，矛盾（m<=P-1 对 P>=3 成立）。故 baby 表无冲突，
//    用"首次出现"存表不会丢解。
//
// [复杂度] 预处理 O(sqrt P) 时间与空间；每次询问 O(sqrt P) 次查表 + O(log P) 快速幂。
//          最坏 P<2^31 ⇒ m<=46341，n<=20 ⇒ 约 1e6 次哈希查找，远低于 1000ms。
// [溢出] P<2^31 ⇒ 两剩余类乘积 < 2^62 < 2^63-1，long long 安全；指数始终用 long long 移位。
// [边界] P=3,g=2：m=2=P-1，g^m≡1，g^(-m)≡1，i=0 即命中全部剩余类，仍正确。
//        不写任何 clamp：查不到（题面保证不会发生）就显式报错退出，绝不输出猜测值。
//
// [子任务覆盖]
// | 子任务 | 约束                  | 本做法            | 验证                                   |
// | 30%    | 2<=A,B,P<=1000        | m<=32             | 穷举 P<=100 全部 (g,A,B) 对拍 + 随机   |
// | 100%   | P<2^31, 2<=g<20, n<=20| m<=46341          | P=2^31-1, n=20, ASan+UBSan, 对拍       |

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// b^e mod mod，mod>=2，e>=0
static ll modpow(ll b, ll e, ll mod) {
    ll r = 1 % mod;
    b %= mod;
    while (e > 0) {
        if (e & 1) r = r * b % mod;
        b = b * b % mod;
        e >>= 1;
    }
    return r;
}

int main() {
    ll g, P;
    if (scanf("%lld %lld", &g, &P) != 2) return 0;
    int n;
    if (scanf("%d", &n) != 1) return 0;

    g %= P;  // 题面保证 g 是原根，故 1<=g<P；取模仅为防御性写法

    // m = ceil(sqrt(P-1))，整数运算，避免浮点 ceil 在完全平方附近出错
    ll m = 1;
    while (m * m < P - 1) ++m;

    // baby 表：g^j -> j (0<=j<m)
    unordered_map<ll, int> baby;
    baby.max_load_factor(0.7f);
    baby.reserve((size_t)m * 2 + 1);
    ll e = 1 % P;
    for (ll j = 0; j < m; ++j) {
        baby.emplace(e, (int)j);  // 由 [推导 3] 幂互不相同，emplace 不覆盖
        e = e * g % P;
    }

    // g^(-m) mod P（P 为素数，g^m != 0）
    ll gm = modpow(g, m, P);
    ll factor = modpow(gm, P - 2, P);

    for (int qi = 0; qi < n; ++qi) {
        ll A, B;
        if (scanf("%lld %lld", &A, &B) != 2) return 0;
        ll cur = A % P;
        ll a = -1;
        for (ll i = 0; i <= m; ++i) {
            unordered_map<ll, int>::const_iterator it = baby.find(cur);
            if (it != baby.end()) {
                a = i * m + it->second;
                break;
            }
            cur = cur * factor % P;
        }
        if (a < 0) {  // 题面保证 A∈<g>，此分支不会触发；不静默兜底
            fprintf(stderr, "no discrete log for A=%lld mod P=%lld\n", A, P);
            return 1;
        }
        printf("%lld\n", modpow(B % P, a, P));
    }
    return 0;
}
