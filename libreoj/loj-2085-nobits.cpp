// LOJ 2085 「NOI2016」循环之美
// 结论：x/y 在 k 进制下纯循环 <=> 约分后分母 y 满足 gcd(y,k)=1（y=1 的整数也算，gcd(1,k)=1 ✓）。
// 数值互不相同 <=> 按最简分数计数，且最简 (x,y) 自身满足 x<=n, y<=m 即可（可取 t=1）。
// 故 答案 = #{1<=x<=n, 1<=y<=m : gcd(x,y)=1 且 gcd(y,k)=1}
//        = Σ_{d<=m, gcd(d,k)=1} μ(d) * floor(n/d) * C(floor(m/d)),
//   其中 C(q)=#{t<=q: gcd(t,k)=1}（周期为 k，可 O(1) 求）。
// 实现用线性筛求 μ；仅 O(min(m,1e7))，m 更大时（需杜教筛）为部分解。
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;
typedef long long ll;

int main() {
    ll n, m; int k;
    if (scanf("%lld %lld %d", &n, &m, &k) != 3) return 0;
    const ll CAP = 10000000;
    ll L = min(m, CAP);

    vector<signed char> mu((size_t)L + 1, 0);
    vector<int> primes;
    vector<char> comp((size_t)L + 1, 0);
    mu[1] = 1;
    for (ll i = 2; i <= L; i++) {
        if (!comp[i]) { primes.push_back((int)i); mu[i] = -1; }
        for (int p : primes) {
            ll v = (ll)p * i;
            if (v > L) break;
            comp[v] = 1;
            if (i % p == 0) { mu[v] = 0; break; }
            mu[v] = (signed char)(-mu[i]);
        }
    }
    // gcd 关于 mod k 周期；C(q) 周期 k
    vector<char> okSmall(k, 0);
    vector<ll> preC(k, 0);          // preC[r] = #{1<=t<=r: gcd(t,k)=1}, r in [0,k)
    ll phiK = 0;
    for (int r = 1; r < k; r++) {
        int a = r, b = k;
        while (b) { int t = a % b; a = b; b = t; }
        okSmall[r] = (a == 1);
        preC[r] = preC[r - 1] + (okSmall[r] ? 1 : 0);
    }
    phiK = preC[k - 1];             // gcd(k,k)=k≠1 (k>=2)，故 φ(k) 就到这里
    auto C = [&](ll q) -> ll { return (q / k) * phiK + preC[q % k]; };

    __int128 ans = 0;
    for (ll d = 1; d <= L; d++) {
        if (mu[d] == 0) continue;
        if (!okSmall[d % k]) continue;
        ll q = n / d;
        if (q == 0) break;                     // d>n 之后 floor(n/d)=0
        ans += (__int128)mu[d] * q * C(m / d);
    }
    // 用 __int128 打印
    if (ans == 0) { puts("0"); return 0; }
    string s;
    bool neg = false;
    if (ans < 0) { neg = true; ans = -ans; }
    while (ans > 0) { s.push_back('0' + (int)(ans % 10)); ans /= 10; }
    if (neg) s.push_back('-');
    reverse(s.begin(), s.end());
    puts(s.c_str());
    return 0;
}
