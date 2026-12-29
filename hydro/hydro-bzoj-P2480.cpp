#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = exgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}
static ll modInv(ll a, ll p) {
    ll x, y;
    ll g = exgcd(a, p, x, y);
    if (g != 1) return -1;
    x %= p;
    if (x < 0) x += p;
    return x;
}
static ll bsgs(ll a, ll b, ll p) {
    a %= p; b %= p;
    if (p == 1) return 0;
    if (b == 1 % p) return 0;
    ll m = (ll)ceil(sqrt((long double)p));
    unordered_map<ll,ll> baby;
    baby.reserve((size_t)m * 2 + 16);
    baby.max_load_factor(0.7f);
    ll e = 1 % p;
    for (ll j = 0; j < m; j++) {
        if (!baby.count(e)) baby[e] = j;
        e = e * a % p;
    }
    ll invE = modInv(e, p);
    if (invE < 0) return -1;
    ll cur = b % p;
    for (ll i = 0; i <= m; i++) {
        auto it = baby.find(cur);
        if (it != baby.end()) return i * m + it->second;
        cur = cur * invE % p;
    }
    return -1;
}
static ll mygcd(ll a, ll b) {
    while (b) { ll t = a % b; a = b; b = t; }
    return a < 0 ? -a : a;
}
static ll exbsgs(ll a, ll b, ll p) {
    if (p == 1) return 0;
    a %= p; b %= p;
    if (b == 1 % p) return 0;
    if (a == 0) return b == 0 ? 1 : -1;
    ll k = 1 % p, add = 0;
    while (true) {
        ll g = mygcd(a, p);
        if (g == 1) break;
        if (b % g != 0) return -1;
        b /= g;
        p /= g;
        k = k * (a / g) % p;
        add++;
        if (k == b) return add;
        if (p == 1) return add;
    }
    ll invk = modInv(k % p, p);
    if (invk < 0) return -1;
    ll target = b % p * invk % p;
    ll x = bsgs(a % p, target, p);
    if (x < 0) return -1;
    return x + add;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll a, p, b;
    while (cin >> a >> p >> b) {
        if (a == 0 && p == 0 && b == 0) break;
        ll ans = exbsgs(a, b, p);
        if (ans < 0) cout << "No Solution\n";
        else cout << ans << "\n";
    }
    return 0;
}
