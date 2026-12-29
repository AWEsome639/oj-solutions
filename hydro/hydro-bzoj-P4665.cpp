#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000009LL;
static ll modpow(ll a, ll e) {
    ll r = 1;
    a %= MOD;
    while (e > 0) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    map<int,int> cntMap;
    for (int i = 0; i < n; i++) {
        int v; cin >> v;
        cntMap[v]++;
    }
    vector<int> counts;
    for (auto &kv : cntMap) counts.push_back(kv.second);
    vector<ll> fact(n + 1), invfact(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[n] = modpow(fact[n], MOD - 2);
    for (int i = n; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;
    auto C = [&](int a, int b) -> ll {
        if (b < 0 || b > a) return 0;
        return fact[a] * invfact[b] % MOD * invfact[a - b] % MOD;
    };
    vector<ll> poly(n + 1, 0), ndp(n + 1, 0);
    poly[0] = 1;
    int deg = 0;
    for (int c : counts) {
        fill(ndp.begin(), ndp.end(), 0);
        for (int k = 0; k <= c; k++) {
            ll w = C(c, k) * invfact[c - k] % MOD;
            if (k & 1) w = (MOD - w) % MOD;
            for (int d = 0; d <= deg; d++) {
                if (!poly[d]) continue;
                ndp[d + k] = (ndp[d + k] + poly[d] * w) % MOD;
            }
        }
        poly.swap(ndp);
        deg += c;
    }
    ll ans = 0;
    for (int K = 0; K <= n; K++) {
        if (poly[K]) ans = (ans + poly[K] * fact[n - K]) % MOD;
    }
    cout << ans << "\n";
    return 0;
}
