#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static ll modpow(ll a, long long e) {
    ll r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}
int main() {
    int TC;
    if (scanf("%d", &TC) != 1) return 0;
    for (int tc = 1; tc <= TC; ++tc) {
        long long N, M;
        scanf("%lld %lld", &N, &M);
        ll total = modpow(M, N);
        ll pal = modpow(M, (N + 1) / 2);
        ll ans = (total - pal) % MOD;
        if (ans < 0) ans += MOD;
        printf("Case %d: %lld\n", tc, ans);
    }
    return 0;
}
