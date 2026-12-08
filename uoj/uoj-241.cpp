// UOJ #241 【UR #16】破坏发射台  --  n,m <= 1e9, mod 998244353
// 题意: 长度 n 的环, m 色, 相邻不同色 且 对径点(距离 n/2)不同色. 求方案数.
// 图 = C_n; n 偶时再加完美匹配 {i, i+n/2} = 梅比乌斯梯 M_{n/2}.
// 设 u = m-1, P = 998244353:
//   n 奇: ((m-1)^n - (m-1))
//   n=2k: (u^2-u+1)^k - 1 + (-u)^(k+1) + u*(2-u)^k
// 推导: 状态 (c_i, c_{i+k}) in {(a,b): a!=b}, 转移 T. 答案 = tr(T^k S), S:(a,b)->(b,a).
// T 在 V 上特征值 {m^2-3m+3, 1, 1-m, 3-m}, S 迹系数 {1,-1,1-m,m-1}.
#include <cstdio>
typedef long long ll;
const ll P = 998244353;
static ll pw(ll b, ll e) {           // b^e mod P (e>=0)
    b %= P; if (b < 0) b += P;
    ll r = 1;
    while (e > 0) { if (e & 1) r = r * b % P; b = b * b % P; e >>= 1; }
    return r;
}
int main(void) {
    ll n, m;
    if (scanf("%lld %lld", &n, &m) != 2) return 0;   // 只从 stdin 读, 不用 argv
    ll u = ((m - 1) % P + P) % P;                    // u = m-1 (mod P)
    ll ans;
    if (n & 1LL) {                                   // 奇数 n: 无对径点 => C_n 色多项式
        ans = (pw(u, n) - u) % P;
    } else {                                         // 偶数 n = 2k
        ll k = n / 2;
        ll A = ((u * u % P - u + 1) % P + P) % P;    // u^2-u+1
        ans = (pw(A, k) - 1) % P;
        ans = (ans + pw((P - u) % P, k + 1)) % P;    // (-u)^(k+1)
        ans = (ans + u % P * pw(((2 - u) % P + P) % P, k)) % P;  // u*(2-u)^k
    }
    ans %= P; if (ans < 0) ans += P;
    printf("%lld\n", ans);
    return 0;
}
