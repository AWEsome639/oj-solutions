#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;

static ll pw(ll b, ll e, ll m){
    ll r = 1 % m; b %= m;
    while (e > 0) { if (e & 1) r = r * b % m; b = b * b % m; e >>= 1; }
    return r;
}


int main(){
    const int LIM = 100000;
    vector<ll> fact(LIM + 1), inv_fact(LIM + 1), inv(LIM + 1);
    fact[0] = 1;
    for (int i = 1; i <= LIM; ++i) fact[i] = fact[i-1] * i % MOD;
    inv[1] = 1;
    for (int i = 2; i <= LIM; ++i) inv[i] = (MOD - MOD / i) * inv[MOD % i] % MOD;
    inv_fact[LIM] = pw(fact[LIM], MOD - 2, MOD);
    for (int i = LIM; i >= 1; --i) inv_fact[i-1] = inv_fact[i] * i % MOD;

    int t; if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int N, M, K;
        scanf("%d %d %d", &N, &M, &K);
        ll sum = 1 % MOD, cur = 1 % MOD;
        for (int j = 1; j <= K && j <= M; ++j) {
            cur = cur * ((M - j + 1) % MOD) % MOD * inv[j] % MOD;
            sum = (sum + cur) % MOD;
        }
        printf("%lld\n", pw(sum, N, MOD));
    }
    return 0;
}
