#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;
ll pw(ll b, ll e) {
    ll r = 1; b %= MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}
int main(){
    int N, M, K;
    scanf("%d %d %d", &N, &M, &K);
    vector<int> deg(N + 1, 0);
    for (int i = 0; i < M; i++) { int u, v; scanf("%d %d", &u, &v); deg[u]++; deg[v]++; }
    int odd = 0;
    for (int i = 1; i <= N; i++) if (deg[i] % 2) odd++;
    int even = N - odd;
    vector<ll> fact(N + 1), inv(N + 1);
    fact[0] = 1;
    for (int i = 1; i <= N; i++) fact[i] = fact[i - 1] * i % MOD;
    inv[N] = pw(fact[N], MOD - 2);
    for (int i = N; i > 0; i--) inv[i - 1] = inv[i] * i % MOD;
    auto C = [&](int n, int k) -> ll {
        if (k < 0 || k > n || n < 0) return 0;
        return fact[n] * inv[k] % MOD * inv[n - k] % MOD;
    };
    ll ans = 0;
    for (int i = 0; i <= K; i += 2) ans = (ans + C(odd, i) * C(even, K - i)) % MOD;
    printf("%lld\n", ans);
    return 0;
}
