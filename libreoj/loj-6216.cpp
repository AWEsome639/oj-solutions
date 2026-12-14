#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll n, T, c;
vector<ll> fact, invfact, pref;

ll power(ll a, ll b, ll mod) {
    ll r = 1 % mod;
    a %= mod;
    while (b) {
        if (b & 1) r = r * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return r;
}

int main() {
    scanf("%lld %lld %lld", &n, &T, &c);
    fact.resize(n + 1);
    invfact.resize(n + 1);
    fact[0] = 1;
    for (ll i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % c;
    invfact[n] = power(fact[n], c - 2, c);
    for (ll i = n; i >= 1; i--) invfact[i - 1] = invfact[i] * i % c;

    pref.resize(n + 1, 0);
    for (ll x = 2; x <= n; x++) {
        ll comb = fact[n] * invfact[x] % c * invfact[n - x] % c;
        ll trees = (x == 1) ? 1 : power(x, x - 2, c);
        pref[x] = (pref[x - 1] + comb * trees) % c;
    }
    while (T--) {
        ll l, r;
        scanf("%lld %lld", &l, &r);
        if (l < 2) l = 2;
        ll ans = 0;
        if (r >= 2) ans = (pref[r] - pref[l - 1] + c) % c;
        printf("%lld\n", ans);
    }
    return 0;
}
// Time: O(n log c + T), Memory: O(n)
