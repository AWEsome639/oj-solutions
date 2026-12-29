#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    vector<ll> fact(100), invfact(100);
    fact[0] = 1;
    for (int i = 1; i < 100; i++) fact[i] = fact[i - 1] * i % MOD;
    auto modpow = [](ll a, ll e) { ll r = 1; while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; } return r; };
    invfact[99] = modpow(fact[99], MOD - 2);
    for (int i = 99; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;
    auto C = [&](int n, int r) -> ll {
        if (r < 0 || r > n) return 0;
        return fact[n] * invfact[r] % MOD * invfact[n - r] % MOD;
    };
    while (T--) {
        int k;
        cin >> k;
        vector<int> c(k);
        int n = 0;
        for (int i = 0; i < k; i++) { cin >> c[i]; n += c[i]; }
        vector<ll> poly(n + 1, 0);
        poly[0] = 1;
        int deg = 0;
        for (int i = 0; i < k; i++) {
            vector<ll> np(n + 1, 0);
            for (int b = 1; b <= c[i]; b++) {
                ll w = C(c[i] - 1, b - 1) * invfact[b] % MOD;
                if ((c[i] - b) & 1) w = (MOD - w) % MOD;
                for (int d = 0; d <= deg; d++) {
                    if (!poly[d]) continue;
                    np[d + b] = (np[d + b] + poly[d] * w) % MOD;
                }
            }
            poly.swap(np);
            deg += c[i];
        }
        ll ans = 0;
        for (int B = 0; B <= n; B++) {
            if (poly[B]) ans = (ans + poly[B] * fact[B]) % MOD;
        }
        cout << ans << "\n";
    }
    return 0;
}
