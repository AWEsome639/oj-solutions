#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll isqrtll(ll x) {
    if (x < 0) return -1;
    ll r = (ll)sqrtl((long double)x);
    while ((__int128)(r + 1) * (r + 1) <= x) ++r;
    while ((__int128)r * r > x) --r;
    return r;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll X, Y, Z;
        scanf("%lld %lld %lld", &X, &Y, &Z);
        ll S = X + Y + Z;
        // total pairs C(n,2)=S
        ll d = 1 + 8 * S;
        ll rd = isqrtll(d);
        if (rd * rd != d) { printf("0\n"); continue; }
        ll n = (1 + rd) / 2;
        if ((ll)((__int128)n * (n - 1) / 2) != S) { printf("0\n"); continue; }
        // c2*(n-c2)=Y
        ll d2 = n * n - 4 * Y;
        if (d2 < 0) { printf("0\n"); continue; }
        ll s2 = isqrtll(d2);
        if (s2 * s2 != d2) { printf("0\n"); continue; }
        vector<ll> c2s;
        if ((n + s2) % 2 == 0) {
            ll a = (n + s2) / 2;
            if (a >= 0 && a <= n) c2s.push_back(a);
        }
        if ((n - s2) % 2 == 0) {
            ll a = (n - s2) / 2;
            if (a >= 0 && a <= n) c2s.push_back(a);
        }
        sort(c2s.begin(), c2s.end());
        c2s.erase(unique(c2s.begin(), c2s.end()), c2s.end());
        ll ans = 0;
        for (ll c2 : c2s) {
            ll sum13 = n - c2;
            ll d1 = sum13 * sum13 - 4 * Z;
            if (d1 < 0) continue;
            ll s1 = isqrtll(d1);
            if (s1 * s1 != d1) continue;
            if ((sum13 + s1) % 2 != 0) continue;
            if (sum13 + s1 < 0) continue;
            // ordered (c1,c3) solutions: 1 if s1==0 else 2 (nonnegative automatic)
            ans += (s1 == 0 ? 1 : 2);
        }
        printf("%lld\n", ans);
    }
    return 0;
}
