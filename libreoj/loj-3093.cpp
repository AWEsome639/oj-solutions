// LOJ 3093 「BJOI2019」光线
// 每层玻璃是双向对称的分光器：透光 t_i=a_i/100，反射 r_i=b_i/100。
// 记栈 S_i=第 i..n 层：A_i=自上向下穿出的比例，B_i=自下向上的返回比例
//   A_i = A_{i+1} * t_i / (1 - r_i B_{i+1}),  B_i = r_i + t_i^2 B_{i+1}/(1 - r_i B_{i+1})
// 把 B 写成既约分式 n/d（模 p 意义下），代入：
//   B_i = (r_i d + (t_i^2-r_i^2) n) / (d - r_i n)          —— 无需每层求逆
// 且每层的分母因子 1-r_i B_{i+1} = d_i/d_{i+1}，于是
//   A_1 = (prod t_i) * (d_{n+1}/d_1) = prod t_i / d_1       —— 望远镜消去
// 只需最后一次逆元。B_{n+1}=0/1 ⇒ d_{n+1}=1。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static const ll INV100 = 570000004LL;  // 100^{-1} mod 1e9+7

static ll pw(ll b, ll e) {
    ll r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = (ll)((__int128)r * b % MOD);
        b = (ll)((__int128)b * b % MOD);
        e >>= 1;
    }
    return r;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> av(n), bv(n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d %d", &av[i], &bv[i]) != 2) return 0;
    }
    ll num = 0, den = 1;   // B_{i+1} = num/den, 初始 B_{n+1}=0/1
    ll prodT = 1;
    for (int i = n - 1; i >= 0; i--) {
        ll t = (ll)av[i] * INV100 % MOD;
        ll r = (ll)bv[i] * INV100 % MOD;
        ll c = (ll)((__int128)t * t % MOD) - (ll)((__int128)r * r % MOD);
        if (c < 0) c += MOD;
        ll nn = ((ll)((__int128)r * den % MOD) + (ll)((__int128)c * num % MOD)) % MOD;
        ll dd = (ll)((__int128)r * num % MOD);
        dd = (den - dd) % MOD;
        if (dd < 0) dd += MOD;
        num = nn;
        den = dd;
        prodT = (ll)((__int128)prodT * t % MOD);
    }
    ll ans = (ll)((__int128)prodT * pw(den, MOD - 2) % MOD);
    printf("%lld\n", ans);
    return 0;
}
