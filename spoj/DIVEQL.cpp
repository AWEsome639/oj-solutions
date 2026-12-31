#include <cstdio>
typedef long long ll;
static const ll MOD = 1000000007LL;
static ll pw(ll b, ll e){
    b %= MOD;
    ll r = 1;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}
int main(){
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll n, p;
        scanf("%lld %lld", &n, &p);
        ll Q = pw(p, n - 1);
        ll S = (Q - 1 + MOD) % MOD * pw(p - 1, MOD - 2) % MOD;
        printf("%lld %lld\n", (Q + S) % MOD, Q);
    }
    return 0;
}
