#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static ll modpow(ll a, ll e) {
    ll r = 1; a %= MOD;
    while (e > 0) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int a, b; ll k;
        scanf("%d %d %lld", &a, &b, &k);
        ll ans = 0;
        for (int d = 1; d <= b; ++d) {
            ll cnt = b / d - (a - 1) / d;
            if (cnt == 0) continue;
            ll term = modpow(d, k) * (cnt % MOD) % MOD;
            ans += term;
            if (ans >= MOD) ans -= MOD;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
