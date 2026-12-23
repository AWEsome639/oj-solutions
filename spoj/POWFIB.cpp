#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static ll powmod(ll a, ll e, ll mod) {
    ll r = 1 % mod;
    a %= mod;
    while (e > 0) {
        if (e & 1) r = r * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return r;
}
static pair<ll,ll> fibPair(ll n) {
    if (n == 0) return {0, 1};
    auto p = fibPair(n >> 1);
    ll a = p.first, b = p.second;
    ll c = a * ((2 * b % MOD - a + MOD) % MOD) % MOD;
    ll d = (a * a % MOD + b * b % MOD) % MOD;
    if (n & 1) return {d, (c + d) % MOD};
    return {c, d};
}
int main() {
    vector<ll> fibs;
    fibs.push_back(1);
    fibs.push_back(2);
    while (true) {
        int sz = (int)fibs.size();
        ll nxt = fibs[sz - 1] + fibs[sz - 2];
        if (nxt > 2000000000LL) break;
        fibs.push_back(nxt);
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        ll N;
        scanf("%lld", &N);
        ll a = N;
        while (true) {
            ll k = (ll)(upper_bound(fibs.begin(), fibs.end(), a) - fibs.begin());
            ll na = N + k;
            if (na == a) break;
            a = na;
        }
        ll b = fibPair(N).first % MOD;
        ll ans = powmod(a % MOD, b, MOD);
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
