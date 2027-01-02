#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;
int main(){
    ll N, D;
    scanf("%lld %lld", &N, &D);
    ll lim = N + D + 10;
    vector<ll> pw(lim);
    pw[0] = 1;
    for (ll i = 1; i < lim; i++) pw[i] = pw[i - 1] * 2 % MOD;
    ll ans = 0;
    for (ll d = 0; d < N; d++) {
        ll L = N - 1 - d;
        if (L <= 0) break;
        ll contrib = 0;
        if (D >= 1 && D <= L) contrib = (contrib + 2 * pw[D]) % MOD;
        ll lo = max(1LL, D - L), hi = min(D - 1, L);
        if (hi >= lo) {
            ll cnt = hi - lo + 1;
            contrib = (contrib + (cnt % MOD) * pw[D - 1]) % MOD;
        }
        if (contrib == 0) continue;
        ans = (ans + pw[d] * contrib) % MOD;
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
