#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;
static const ll MOD = 998244353LL;

pair<ll, ll> fib(ll n, ll m) {
    if (n == 0) return make_pair(0LL, 1 % m);
    pair<ll, ll> p = fib(n >> 1, m);
    ll a = p.first, b = p.second;
    ll two_b_minus_a = ((2 * b) % m - a + m) % m;
    ll c = (ll)((lll)a * two_b_minus_a % m);
    ll d = (ll)(((lll)a * a + (lll)b * b) % m);
    if (n & 1) return make_pair(d, (c + d) % m);
    return make_pair(c, d);
}

ll modpow(ll a, ll e) {
    ll r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = (ll)((lll)r * a % MOD);
        a = (ll)((lll)a * a % MOD);
        e >>= 1;
    }
    return r;
}

int main() {
    ll a1, a2, k;
    if (scanf("%lld %lld %lld", &a1, &a2, &k) != 3) return 0;
    if (k == 1) { printf("%lld\n", a1 % MOD); return 0; }
    if (k == 2) { printf("%lld\n", a2 % MOD); return 0; }
    if (a1 == 0 || a2 == 0) { printf("0\n"); return 0; }
    ll m = MOD - 1;
    ll e1 = fib(k - 2, m).first;
    ll e2 = fib(k - 1, m).first;
    ll ans = (ll)((lll)modpow(a1 % MOD, e1) * modpow(a2 % MOD, e2) % MOD);
    printf("%lld\n", ans);
    return 0;
}
