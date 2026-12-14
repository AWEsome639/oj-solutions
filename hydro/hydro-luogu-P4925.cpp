#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll mod_pow(ll a, ll e, ll mod) {
    ll res = 1 % mod;
    a %= mod;
    if (a < 0) a += mod;
    while (e > 0) {
        if (e & 1LL) res = res * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll k, L, p;
    cin >> k >> L >> p;

    ll s, w;
    cin >> s >> w;

    if (p == 1) {
        cout << 0 << '\n';
        return 0;
    }

    if (L == 1) {
        if (s == 0) cout << (k % p) << '\n';
        else cout << (1 % p) << '\n';
        return 0;
    }

    ll ans;
    if (s == 0) {
        ans = (k % p) * ((k - 1) % p) % p;
    } else {
        ans = (k - 1) % p;
    }

    ll base = ((k - 2) % p + p) % p;
    ans = ans * mod_pow(base, L - 2, p) % p;

    cout << ans << '\n';
    return 0;
}
