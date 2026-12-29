#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static ll modpow(ll a, ll e) {
    ll r = 1;
    while (e > 0) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> a(M);
    int maxA = 0;
    for (int i = 0; i < M; i++) { cin >> a[i]; maxA = max(maxA, a[i]); }
    int LIM = maxA + N + 5;
    vector<ll> fact(LIM), invfact(LIM);
    fact[0] = 1;
    for (int i = 1; i < LIM; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[LIM - 1] = modpow(fact[LIM - 1], MOD - 2);
    for (int i = LIM - 1; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;
    auto C = [&](int n, int r) -> ll {
        if (r < 0 || r > n) return 0;
        return fact[n] * invfact[r] % MOD * invfact[n - r] % MOD;
    };
    ll ans = 0;
    for (int k = 1; k <= N; k++) {
        ll ways = 1;
        for (int i = 0; i < M; i++) {
            ways = ways * C(a[i] + k - 1, k - 1) % MOD;
        }
        ll term = C(N, N - k) * ways % MOD;
        if ((N - k) & 1) ans = (ans - term + MOD) % MOD;
        else ans = (ans + term) % MOD;
    }
    cout << ans % MOD << "\n";
    return 0;
}
