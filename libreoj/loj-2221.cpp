#include <cstdio>
typedef long long ll;
typedef unsigned long long ull;
ll n, sa, sb, sc, sd, a1, md;
inline ll F(ll x) {
    ull t = ((ull)(sa % md) * (ull)x + (ull)(sb % md)) % (ull)md;
    t = (t * (ull)x + (ull)(sc % md)) % (ull)md;
    t = (t * (ull)x + (ull)(sd % md)) % (ull)md;
    return (ll)t;
}
int main() {
    if (scanf("%lld %lld %lld %lld %lld %lld %lld", &n, &sa, &sb, &sc, &sd, &a1, &md) != 7) return 0;
    ll prev2 = 0, prev = a1 % md;
    ll best = 0, pref = prev;
    bool zero = (prev == 0);
    for (ll i = 2; i <= n; i++) {
        ll cur = (F(prev) + F(prev2)) % md;
        if (pref - cur > best) best = pref - cur;
        if (cur > pref) pref = cur;
        if (cur == 0) zero = true;
        prev2 = prev; prev = cur;
    }
    ll ans = (best + 1) / 2;
    if (zero && ans < 1) ans = 1;
    printf("%lld\n", ans);
    return 0;
}
