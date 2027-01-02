#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;

ll pw(ll a, ll b) { ll r = 1; a %= MOD; while (b) { if (b & 1) r = r * a % MOD; a = a * a % MOD; b >>= 1; } return r; }

int main() {
    ll N, M, K;
    if (scanf("%lld %lld %lld", &N, &M, &K) != 3) return 0;
    ll ans;
    if (N == 1 && M == 1) {
        ans = K % MOD;
    } else if (N == 1) {
        ans = pw(K, M);
    } else if (M == 1) {
        ans = pw(K, N);
    } else {
        // pairs with max(A) <= min(B): sum_a (a^N-(a-1)^N)*(K-a+1)^M
        ans = 0;
        ll prev = 0;  // (a-1)^N
        for (ll a = 1; a <= K; a++) {
            ll cur = pw(a, N);
            ll d = (cur - prev + MOD) % MOD;
            prev = cur;
            ll g = pw(K - a + 1, M);
            ans = (ans + d * g) % MOD;
        }
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
