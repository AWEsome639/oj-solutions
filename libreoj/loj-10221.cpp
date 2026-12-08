// LOJ 10221 「一本通 6.5 例 3」Fibonacci 前 n 项和
// S_n = f_{n+2} - 1; 用快速倍增求 f_{n+2} mod m. O(log n)
// 乘法一律走 __int128, 保证 m 达到题面上界(1e9+10)时不溢出
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static inline ll mulmod(ll a, ll b, ll m) {
    return (ll)((__int128)a * b % m);
}

// 返回 {F(n) mod m, F(n+1) mod m}, F(0)=0, F(1)=1
static pair<ll, ll> fib(ll n, ll m) {
    if (n == 0) return {0, 1 % m};
    pair<ll, ll> p = fib(n >> 1, m);
    ll a = p.first, b = p.second;
    ll two_b = (2 * b) % m;
    ll c = mulmod(a, (two_b - a + m) % m, m);           // F(2k)
    ll d = (mulmod(a, a, m) + mulmod(b, b, m)) % m;     // F(2k+1)
    if (n & 1) return {d, (c + d) % m};
    return {c, d};
}

int main() {
    ll n, m;
    if (scanf("%lld %lld", &n, &m) != 2) return 0;
    if (m <= 1) { printf("0\n"); return 0; }
    ll f = fib(n + 2, m).first;                          // f_{n+2} mod m
    ll ans = ((f - 1) % m + m) % m;
    printf("%lld\n", ans);
    return 0;
}
