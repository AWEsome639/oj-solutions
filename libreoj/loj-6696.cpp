#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 19491001;

struct Ring {
    ll u, v;
    bool operator<(const Ring& o) const {
        return u != o.u ? u < o.u : v < o.v;
    }
};

int d;
ll mulU(ll a, ll b, ll c, ll dd) { // (a+b w)(c+dd w) -> u
    if (d == 4) return (a*c - b*dd) % MOD;
    return (a*c - b*dd) % MOD;
}
ll mulV(ll a, ll b, ll c, ll dd) {
    if (d == 4) return (a*dd + b*c) % MOD;
    return (a*dd + b*c + b*dd) % MOD;
}

Ring mul(const Ring& x, const Ring& y) {
    Ring r;
    r.u = ((x.u*y.u - x.v*y.v) % MOD + MOD) % MOD;
    if (d == 4) r.v = (x.u*y.v + x.v*y.u) % MOD;
    else r.v = (x.u*y.v + x.v*y.u + x.v*y.v) % MOD;
    r.v = (r.v % MOD + MOD) % MOD;
    return r;
}

Ring powRing(Ring x, ll e) {
    Ring r{1, 0};
    while (e > 0) {
        if (e & 1) r = mul(r, x);
        x = mul(x, x);
        e >>= 1;
    }
    return r;
}

ll modpow(ll a, ll e) {
    ll r = 1; a %= MOD;
    while (e > 0) { if (e&1) r=r*a%MOD; a=a*a%MOD; e>>=1; }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n, k;
    cin >> n >> k >> d;

    vector<Ring> roots;
    if (d == 4) {
        roots = {{1,0},{0,1},{-1,0},{0,-1}};
    } else {
        roots = {{1,0},{0,1},{-1,1},{-1,0},{0,-1},{1,-1}};
    }
    for (auto& r : roots) {
        r.u = (r.u % MOD + MOD) % MOD;
        r.v = (r.v % MOD + MOD) % MOD;
    }

    map<Ring, ll> dp;
    dp[{0,0}] = 1;
    for (ll t = 0; t < k; t++) {
        map<Ring, ll> ndp;
        for (auto& kv : dp) {
            for (auto& rt : roots) {
                Ring nr{kv.first.u + rt.u, kv.first.v + rt.v};
                nr.u = ((nr.u % MOD) + MOD) % MOD;
                nr.v = ((nr.v % MOD) + MOD) % MOD;
                ndp[nr] = (ndp[nr] + kv.second) % MOD;
            }
        }
        dp.swap(ndp);
    }

    ll sum = 0;
    for (auto& kv : dp) {
        Ring p = powRing(kv.first, n);
        sum = (sum + kv.second * p.u) % MOD;
    }
    ll invd = modpow(d, MOD-2);
    ll factor = modpow(invd, k);
    ll ans = sum * factor % MOD;
    cout << ans << "\n";
    return 0;
}
// Time: O(k^2 * d + S log n), Memory: O(k^2)
