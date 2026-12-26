#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static const ll inv2 = 500000004LL;
static const ll inv6 = 166666668LL;

static inline ll tri(ll x) { return (x % MOD) * ((x + 1) % MOD) % MOD * inv2 % MOD; }
static inline ll c3(ll x) {
    if (x < 2) return 0;
    return (x % MOD) * ((x + 1) % MOD) % MOD * ((x - 1 + MOD) % MOD) % MOD * inv6 % MOD;
}
static inline ll cmod(ll X, ll Y) {
    ll res = tri(X) * tri(Y) % MOD;
    res = (res + (Y % MOD) * c3(X)) % MOD;
    res = (res + (X % MOD) * c3(Y)) % MOD;
    return res;
}
static ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> last(n + 1, 0);
    vector<ll> pc(n + 1, 0), p2(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        int x;
        scanf("%d", &x);
        int prev = last[x];
        ll X = i - prev;
        ll Y = n - i + 1;
        pc[x] += cmod(X, Y);
        if (pc[x] >= MOD) pc[x] -= MOD;
        ll sumL = (tri(i) - tri(prev) + MOD) % MOD;
        p2[x] = (p2[x] + sumL * tri(n - i + 1)) % MOD;
        last[x] = i;
    }
    ll A = 0;
    for (int len = 1; len <= n; len++) {
        ll cnt = n - len + 1;
        A = (A + (cnt % MOD) * tri(len)) % MOD;
    }
    ll total = A * A % MOD;
    ll sum1 = 0, sum2 = 0;
    for (int x = 1; x <= n; x++) {
        if (last[x] == 0) continue;
        ll sc = cmod(x, n - x + 1);
        sum1 = (sum1 + pc[x] * sc) % MOD;
        ll ds = tri(x) * tri(n - x + 1) % MOD;
        sum2 = (sum2 + p2[x] * ds) % MOD;
    }
    ll ans = (sum1 - sum2 + MOD) % MOD;
    ans = ans * modpow(total, MOD - 2) % MOD;
    printf("%lld\n", ans);
    return 0;
}
