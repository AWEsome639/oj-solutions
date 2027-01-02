#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;

int main(){
    int N, M;
    if(scanf("%d %d", &N, &M) != 2) return 0;
    int lim = N + 40;
    if(lim > M + 40) lim = N + 40;
    vector<ll> fact(lim + 1), inv(lim + 1);
    fact[0] = 1;
    for(int i = 1; i <= lim; ++i) fact[i] = fact[i-1] * i % MOD;
    auto pw = [](ll x, ll e){ ll r = 1; x %= MOD; while(e > 0){ if(e & 1) r = r * x % MOD; x = x * x % MOD; e >>= 1; } return r; };
    inv[lim] = pw(fact[lim], MOD - 2);
    for(int i = lim; i >= 1; --i) inv[i-1] = inv[i] * i % MOD;
    auto C = [&](int n, int k)->ll{ if(k < 0 || k > n) return 0; return fact[n] * inv[k] % MOD * inv[n-k] % MOD; };

    vector<int> spf(M + 1, 0);
    for(int i = 2; i <= M; ++i){
        if(!spf[i]){ if((ll)i * i <= M) for(ll j = (ll)i * i; j <= M; j += i) if(!spf[j]) spf[j] = i; }
    }
    for(int i = 2; i <= M; ++i) if(!spf[i]) spf[i] = i;

    ll ans = 0;
    for(int d = 1; d <= M; ++d){
        int x = d;
        ll cur = 1;
        while(x > 1){
            int p = spf[x];
            int e = 0;
            while(x % p == 0){ x /= p; ++e; }
            cur = cur * C(e + N - 1, N - 1) % MOD;
        }
        ans += cur;
        if(ans >= MOD) ans -= MOD;
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
