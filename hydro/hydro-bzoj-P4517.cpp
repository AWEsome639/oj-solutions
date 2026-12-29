#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static ll modpow(ll a, ll e) {
    ll r = 1;
    a %= MOD;
    while (e > 0) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    vector<pair<int,int>> qs(T);
    int maxN = 0;
    for (int i = 0; i < T; i++) {
        int n, m; cin >> n >> m;
        qs[i] = {n, m};
        if (n > maxN) maxN = n;
    }
    vector<ll> fact(maxN + 1), invfact(maxN + 1), der(maxN + 1);
    fact[0] = 1;
    for (int i = 1; i <= maxN; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[maxN] = modpow(fact[maxN], MOD - 2);
    for (int i = maxN; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;
    der[0] = 1;
    if (maxN >= 1) der[1] = 0;
    for (int i = 2; i <= maxN; i++) der[i] = (ll)(i - 1) * ((der[i - 1] + der[i - 2]) % MOD) % MOD;
    for (auto &q : qs) {
        int n = q.first, m = q.second;
        if (m > n) { cout << 0 << "\n"; continue; }
        ll C = fact[n] * invfact[m] % MOD * invfact[n - m] % MOD;
        cout << C * der[n - m] % MOD << "\n";
    }
    return 0;
}
