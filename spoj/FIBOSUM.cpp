#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static pair<ll,ll> fib(ll n) {
    if (n == 0) return make_pair(0LL, 1LL);
    pair<ll,ll> p = fib(n >> 1);
    ll a = p.first, b = p.second;
    ll c = a * ((2 * b % MOD - a + MOD) % MOD) % MOD;
    ll d = (a * a % MOD + b * b % MOD) % MOD;
    if (n & 1) return make_pair(d, (c + d) % MOD);
    return make_pair(c, d);
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll N, M;
        scanf("%lld %lld", &N, &M);
        ll ans = (fib(M + 2).first - fib(N + 1).first + MOD) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
