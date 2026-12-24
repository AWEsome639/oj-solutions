#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
ll pref(ll n) {
    if (n <= 0) return 0;
    ll res = 0;
    for (ll f = 1; f <= n; f *= 10) {
        ll high = n / (f * 10);
        int cur = (int)((n / f) % 10);
        ll low = n % f;
        ll t = (high % MOD) * 45 % MOD * (f % MOD) % MOD;
        t = (t + (ll)cur * (cur - 1) / 2 % MOD * (f % MOD)) % MOD;
        t = (t + (ll)cur * ((low + 1) % MOD)) % MOD;
        res = (res + t) % MOD;
        if (f > n / 10) break;
    }
    return res;
}
int main() {
    int q;
    if (scanf("%d", &q) != 1) return 0;
    while (q--) {
        ll l, r;
        scanf("%lld %lld", &l, &r);
        ll ans = (pref(r) - pref(l - 1)) % MOD;
        if (ans < 0) ans += MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
