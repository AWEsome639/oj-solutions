#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static pair<ll,ll> fib(ll n, ll mod) {
    if (n == 0) return {0, 1 % mod};
    pair<ll,ll> h = fib(n >> 1, mod);
    ll a = h.first, b = h.second;
    ll c = a * ((2 * b % mod - a + mod) % mod) % mod;
    ll d = (a * a % mod + b * b % mod) % mod;
    if (n & 1) return {d, (c + d) % mod};
    return {c, d};
}
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        ll n, M;
        scanf("%lld %lld", &n, &M);
        ll f = fib(n + 2, M).first;
        ll res = (2 * f) % M;
        res = (res - (n % M) + M) % M;
        res = (res - 2 % M + M) % M;
        printf("%lld\n", res);
    }
    return 0;
}
