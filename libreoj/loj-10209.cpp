// LibreOJ #10209 「一本通 6.4 例 1」青蛙的约会
// 原题：POJ 1061
// 解同余方程 (m - n) * t ≡ (y - x) (mod L)，扩展欧几里得求最小非负解。
// 复杂度 O(log L)。
#include <cstdio>

typedef long long ll;

// 返回 gcd(a, b)，并求出 p、q 使 a * p + b * q = gcd(a, b)。
// 调用时保证 a >= 0 且 b > 0。
static ll exgcd(ll a, ll b, ll &p, ll &q) {
    if (b == 0) {
        p = 1;
        q = 0;
        return a;
    }
    ll g = exgcd(b, a % b, q, p);
    q -= (a / b) * p;
    return g;
}

int main() {
    ll x, y, m, n, L;
    if (scanf("%lld %lld %lld %lld %lld", &x, &y, &m, &n, &L) != 5) return 0;

    // 把系数与右端项都规范到 [0, L)，避免 m - n 为负时的取模问题。
    ll a = ((m - n) % L + L) % L;   // 相对速度
    ll c = ((y - x) % L + L) % L;   // 距离差

    ll p, q;
    ll g = exgcd(a, L, p, q);       // a * p + L * q = g, g = gcd(a, L)

    if (c % g != 0) {               // 不同余，永远追不上
        printf("Impossible\n");
        return 0;
    }

    ll mod = L / g;                 // 约去 g 后模数
    // p 与 c / g 均小于 2.1e9，乘积 < 4.5e18，long long 可容纳。
    ll t = (p % mod) * (c / g) % mod;
    t = (t % mod + mod) % mod;      // 最小非负解
    printf("%lld\n", t);
    return 0;
}
