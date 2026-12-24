#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;
static const ll MOD = 1000000007LL;
static const ll INV2 = 500000004LL;
static const ll INV6 = 166666668LL;
ll norm(ll x) { x %= MOD; if (x < 0) x += MOD; return x; }
ll sum1to(ll x) {
    if (x <= 0) return 0;
    ll a = x % MOD, b = (x + 1) % MOD;
    return a * b % MOD * INV2 % MOD;
}
ll sum2to(ll x) {
    if (x <= 0) return 0;
    ll a = x % MOD, b = (x + 1) % MOD, c = ((2 % MOD) * (x % MOD) + 1) % MOD;
    return a * b % MOD * c % MOD * INV6 % MOD;
}
int main() {
    ll n, k;
    if (scanf("%lld %lld", &n, &k) != 2) return 0;
    ll M = (3 * n) / k;
    ll ans = 0;
    ll ds[4] = {0, n, 2 * n, 3 * n};
    ll coef[4] = {1, -3, 3, -1};
    for (int t = 0; t < 4; ++t) {
        ll d = ds[t];
        ll c = d + 1;               // C(mk-(d+1), 2)
        ll L = (d + 3 + k - 1) / k; // mk-d-1 >= 2
        if (L < 1) L = 1;
        if (L > M) continue;
        ll cnt = norm((M - L + 1) % MOD);
        ll S1 = norm(sum1to(M) - sum1to(L - 1));
        ll S2 = norm(sum2to(M) - sum2to(L - 1));
        ll km = k % MOD, cm = c % MOD;
        // sum ( (mk-c)^2 - (mk-c) ) / 2
        ll A = km * km % MOD * S2 % MOD;
        ll B = ((2 % MOD) * km % MOD * cm % MOD + km) % MOD * S1 % MOD;
        ll C = (cm * cm % MOD + cm) % MOD * cnt % MOD;
        ll part = norm(A - B + C) * INV2 % MOD;
        if (coef[t] == 1) ans = norm(ans + part);
        else if (coef[t] == -1) ans = norm(ans - part);
        else if (coef[t] == -3) ans = norm(ans - 3 * part % MOD);
        else ans = norm(ans + 3 * part % MOD);
    }
    printf("%lld\n", ans);
    return 0;
}
