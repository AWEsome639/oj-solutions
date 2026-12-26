#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll MOD = 998244353LL;

int main() {
    int n;
    ll q;
    if (scanf("%d %lld", &n, &q) != 2) return 0;
    ll qm1 = (q - 1 + MOD) % MOD;
    ll C = 2 * qm1 % MOD;
    int M = 2 * n;
    vector<int> inv(M + 1);
    inv[1] = 1;
    for (int i = 2; i <= M; i++) {
        inv[i] = (int)(MOD - (MOD / i) * (ll)inv[MOD % i] % MOD);
    }
    ll term = 1;
    for (int i = 1; i <= M; i++) term = term * i % MOD;
    ll ans = 0;
    for (int t = 0; t <= n; t++) {
        ans += term;
        if (ans >= MOD) ans -= MOD;
        if (t < n) {
            ll a = (ll)(n - t) % MOD;
            ll b = (ll)(M - 2 * t) % MOD;
            ll c = (ll)(M - 2 * t - 1) % MOD;
            term = term * a % MOD * a % MOD * C % MOD;
            term = term * inv[t + 1] % MOD * inv[b] % MOD * inv[c] % MOD;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
