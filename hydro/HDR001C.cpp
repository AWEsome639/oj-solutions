#pragma GCC optimize("O2")
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;
static const ll MOD = 998244353;

static inline ll norm(ll x) {
    x %= MOD;
    if (x < 0) x += MOD;
    return x;
}
static inline ll mul(ll a, ll b) { return (ll)((__int128)a * b % MOD); }

static pair<ll, ll> moments(ll l, ll r) {
    // returns (E[x], E[x^2]) mod MOD
    ll lm = norm(l), rm = norm(r);
    ll ex = mul((lm + rm) % MOD, (MOD + 1) / 2);
    // 2l^2 + 2lr - l + 2r^2 + r
    ll num = 0;
    num = (num + 2 * mul(lm, lm)) % MOD;
    num = (num + 2 * mul(lm, rm)) % MOD;
    num = (num - lm + MOD) % MOD;
    num = (num + 2 * mul(rm, rm)) % MOD;
    num = (num + rm) % MOD;
    ll inv6 = 166374059LL; // 6^{-1} mod 998244353
    ll ex2 = mul(num, inv6);
    return make_pair(ex, ex2);
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll a, b, c, d;
        scanf("%lld %lld %lld %lld", &a, &b, &c, &d);
        ll L = a + c, R = b + d;
        ll cnt;
        if (L < 0 && R > 0) {
            ll mx = (-L > R) ? (-L) : R;
            cnt = mx + 1;
        } else {
            cnt = R - L + 1;
        }
        pair<ll, ll> X = moments(a, b);
        pair<ll, ll> Y = moments(c, d);
        ll ex = X.first, ex2 = X.second;
        ll ey = Y.first, ey2 = Y.second;
        ll ans = (ex2 + ey2) % MOD;
        ans = (ans + 2 * mul(ex, ey)) % MOD;
        printf("%lld %lld\n", cnt, ans);
    }
    return 0;
}
