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
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<ll> fact(N + 1), invfact(N + 1);
    fact[0] = 1;
    for (int i = 1; i <= N; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[N] = modpow(fact[N], MOD - 2);
    for (int i = N; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;
    auto C = [&](int n, int r) -> ll {
        if (r < 0 || r > n) return 0;
        return fact[n] * invfact[r] % MOD * invfact[n - r] % MOD;
    };
    vector<ll> val(N + 1);
    val[0] = 2;
    for (int i = 1; i <= N; i++) val[i] = val[i - 1] * val[i - 1] % MOD;
    int M = N - K;
    if (M == 0) { cout << 1 << "\n"; return 0; }
    ll sum = 0;
    for (int k = 0; k <= M; k++) {
        ll term = C(M, k) * val[k] % MOD;
        if ((M - k) & 1) { sum -= term; if (sum < 0) sum += MOD; }
        else { sum += term; if (sum >= MOD) sum -= MOD; }
    }
    ll ans = C(N, K) * sum % MOD;
    cout << ans << "\n";
    return 0;
}
