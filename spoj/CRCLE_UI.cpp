#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static ll modpow(ll a, ll e) {
    ll r = 1; a %= MOD;
    while (e > 0) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
static ll decMod(const string &s, ll mod) {
    ll r = 0;
    for (char ch : s) r = (r * 10 + (ch - '0')) % mod;
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        string N, K;
        cin >> N >> K;
        ll baseMod = (decMod(K, MOD) - 1 + MOD) % MOD;
        ll powPart;
        if (baseMod == 0) {
            powPart = 0; // N > 1 > 0
        } else {
            ll expMod = decMod(N, MOD - 1);
            powPart = modpow(baseMod, expMod);
        }
        bool even = ((N.back() - '0') % 2 == 0);
        ll ans;
        if (even) ans = (powPart + baseMod) % MOD;
        else ans = (powPart - baseMod + MOD) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
