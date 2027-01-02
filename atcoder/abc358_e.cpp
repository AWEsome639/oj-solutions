#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;

ll pw(ll a, ll b) { ll r = 1; a %= MOD; while (b) { if (b & 1) r = r * a % MOD; a = a * a % MOD; b >>= 1; } return r; }

int main() {
    int K;
    if (scanf("%d", &K) != 1) return 0;
    vector<int> C(26);
    for (int i = 0; i < 26; i++) scanf("%d", &C[i]);
    int N = K;
    vector<ll> fact(N + 1), invfact(N + 1);
    fact[0] = 1;
    for (int i = 1; i <= N; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[N] = pw(fact[N], MOD - 2);
    for (int i = N; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;
    auto comb = [&](int n, int k) -> ll {
        if (k < 0 || k > n || n < 0) return 0;
        return fact[n] * invfact[k] % MOD * invfact[n - k] % MOD;
    };
    vector<ll> dp(K + 1, 0);
    dp[0] = 1;
    for (int c = 0; c < 26; c++) {
        if (C[c] == 0) continue;
        vector<ll> ndp(K + 1, 0);
        for (int j = 0; j <= K; j++) {
            if (dp[j] == 0) continue;
            int lim = min(C[c], K - j);
            for (int t = 0; t <= lim; t++) {
                ndp[j + t] = (ndp[j + t] + dp[j] * comb(j + t, t)) % MOD;
            }
        }
        dp = ndp;
    }
    ll ans = 0;
    for (int j = 1; j <= K; j++) ans = (ans + dp[j]) % MOD;
    printf("%lld\n", ans);
    return 0;
}
