#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll MOD = 1000000007LL;
static const ll P = 500000003LL;

ll modpow(ll a, ll e, ll m) {
    ll r = 1 % m;
    a %= m;
    while (e > 0) {
        if (e & 1) r = (__int128)r * a % m;
        a = (__int128)a * a % m;
        e >>= 1;
    }
    return r;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);
    for (int i = 0; i < n; i++) {
        if (a[i] % MOD == 0) {
            printf("0\n");
            return 0;
        }
    }
    int N = n - 1;
    vector<ll> fact(N + 1), invfact(N + 1);
    fact[0] = 1;
    for (int i = 1; i <= N; i++) fact[i] = fact[i - 1] * i % P;
    invfact[N] = modpow(fact[N], P - 2, P);
    for (int i = N; i >= 1; i--) invfact[i - 1] = invfact[i] * i % P;
    ll ans = 1;
    for (int i = 0; i < n; i++) {
        int k = i;
        // C(N,k) mod P
        ll rp = fact[N] * invfact[k] % P * invfact[N - k] % P;
        // C(N,k) mod 2: odd iff (k & (N-k)) == 0
        ll r2 = ((k & (N - k)) == 0) ? 1 : 0;
        ll e = rp + P * (((r2 - rp) % 2 + 2) % 2);
        ans = (__int128)ans * modpow(a[i] % MOD, e, MOD) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
