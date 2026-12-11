#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;
static ll fact[1024], invf[1024];
static ll pw(ll a, ll e) {
    ll r = 1;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
static ll poly[1024], np[1024];
int main() {
    int n;
    ll cap[4];
    if (scanf("%d %lld %lld %lld %lld", &n, &cap[0], &cap[1], &cap[2], &cap[3]) != 5) return 0;
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
    invf[n] = pw(fact[n], MOD - 2);
    for (int i = n; i > 0; i--) invf[i - 1] = invf[i] * i % MOD;
    ll ans = 0;
    int sgn = 1;
    for (int k = 0; ; k++) {
        int m = n - 4 * k;
        if (m < 0) break;
        ll bd[4];
        bool bad = false;
        for (int i = 0; i < 4; i++) { bd[i] = cap[i] - k; if (bd[i] < 0) bad = true; }
        if (bad) break;
        int deg = 0;
        poly[0] = 1;
        for (int t = 1; t <= m; t++) poly[t] = 0;
        for (int i = 0; i < 4; i++) {
            int ci = (int)min<ll>(bd[i], m);
            for (int t = 0; t <= m; t++) {
                int lo = t - ci; if (lo < 0) lo = 0;
                int hi = t < deg ? t : deg;
                ll s = 0;
                for (int j = lo; j <= hi; j++) s = (s + poly[j] * invf[t - j]) % MOD;
                np[t] = s;
            }
            deg = min(m, deg + ci);
            for (int t = 0; t <= m; t++) poly[t] = np[t];
        }
        ll inner = poly[m];
        int nm = n - 3 * k;
        ll term = fact[nm] * invf[k] % MOD * inner % MOD;
        if (sgn > 0) ans += term; else ans -= term;
        ans %= MOD;
        sgn = -sgn;
    }
    ans %= MOD;
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
