#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll phi(ll n) {
    ll r = n, x = n;
    for (ll p = 2; p * p <= x; p += (p == 2 ? 1 : 2)) {
        if (x % p == 0) {
            while (x % p == 0) x /= p;
            r = r / p * (p - 1);
        }
    }
    if (x > 1) r = r / x * (x - 1);
    return r;
}
static ll powmod(ll a, ll e, ll mod) {
    if (mod == 1) return 0;
    ll r = 1 % mod;
    a %= mod;
    while (e > 0) {
        if (e & 1) r = r * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return r;
}
static ll solve(ll p) {
    if (p == 1) return 0;
    ll ph = phi(p);
    ll e = solve(ph) + ph;
    return powmod(2, e, p);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        ll p;
        cin >> p;
        cout << solve(p) << "\n";
    }
    return 0;
}
