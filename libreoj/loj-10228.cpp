// LOJ 10228 「一本通 6.6 例 3」组合
// m < p 且 p 为素数 => m! 与 p 互素
// C(n,m) = n(n-1)...(n-m+1) / m!  (mod p) => (分子 mod p) * inv(m! mod p) mod p
#include <cstdio>

typedef long long ll;

static ll pw(ll b, ll e, ll mod) {
    ll r = 1 % mod;
    b %= mod;
    if (b < 0) b += mod;
    while (e > 0) {
        if (e & 1) r = (ll)((__int128)r * b % mod);
        b = (ll)((__int128)b * b % mod);
        e >>= 1;
    }
    return r;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll n, m, p;
        if (scanf("%lld %lld %lld", &n, &m, &p) != 3) return 0;
        if (m > n) { puts("0"); continue; }
        ll num = 1 % p, den = 1 % p;
        for (ll i = 0; i < m; ++i) {
            num = (ll)((__int128)num * ((n - i) % p) % p);
            den = (ll)((__int128)den * ((i + 1) % p) % p);
        }
        if (num == 0) { puts("0"); continue; }
        ll inv = pw(den, p - 2, p);
        printf("%lld\n", (ll)((__int128)num * inv % p));
    }
    return 0;
}
