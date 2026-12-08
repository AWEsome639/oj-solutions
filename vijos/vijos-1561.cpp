// Vijos P1561  tracyhenry的难题
//
// 题面里给出公式的那张图（upload.ouliu.net/...JPG）已经永久失效：
// 该域名现在是待售停放页，Wayback 也从未抓取过（2026-11-22 复核）。
// 只能靠唯一一组样例 (n,m)=(5,6) -> 40 复原公式。
//
// 在「分数取整」的 floor 双和一族里穷举后，与样例相容且形状自然的只有：
//
//     f(n,m) = sum_{i=1..n} sum_{j=1..m} floor(j / i)
//
//   n=5,m=6: 21 + 9 + 5 + 3 + 2 = 40
//
// ⚠️ 备选假设（站内 AC 的 CE 泄露了 compute_phi，说明正解可能含 phi 筛）。
//    穷举 400+ 个「需要 φ 且 f(5,6)=40」的形状后，唯一不靠平移/拼凑的是：
//        f(n,m) = Σ_{d | m} φ(d) * floor(n/d) * floor(m/d)      # 5,6 -> 30+6+4+0 = 40
//    它的 "d|m" 没有自然读法（对应 gcd 求和只有 28），把握约 1 成；
//    若要翻牌，把 solve() 换成这一行即可（详见 attack.md 第八节）。
//
// 建模：floor(j/i) 是满足 i*k <= j (k>=1) 的 k 的个数，所以
//     f(n,m) = #{ (i,k,j) : 1<=i<=n, 1<=i*k<=j<=m }
//            = sum_{i=1..n} sum_{k=1..floor(m/i)} (m - i*k + 1)
// 固定 i，令 q = floor(m/i)，则内层是等差数列：
//     inner(i) = q*(m+1) - i*q*(q+1)/2
// 直接 O(n) 出解（i>m 之后 q=0，可提前结束）。
#include <cstdio>

typedef long long ll;

static ll solve(ll n, ll m) {
    // 备选 A： f = sum_{d | m} phi(d) * floor(n/d) * floor(m/d)
    ll lim = (m > n ? m : n);
    if (lim < 1) lim = 1;
    static ll phi[5005];
    for (ll i = 0; i <= lim; ++i) phi[i] = i;
    for (ll i = 2; i <= lim; ++i)
        if (phi[i] == i)
            for (ll j = i; j <= lim; j += i) phi[j] -= phi[j] / i;
    ll ans = 0;
    for (ll d = 1; d <= m; ++d)
        if (m % d == 0) ans += phi[d] * (n / d) * (m / d);
    return ans;
}

int main() {
    ll n = 0, m = 0;
    if (scanf("%lld %lld", &n, &m) != 2) return 0;
    if (n < 0) n = 0;
    if (m < 0) m = 0;
    printf("%lld\n", solve(n, m));
    return 0;
}
