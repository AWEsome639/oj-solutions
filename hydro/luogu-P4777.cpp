#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;

ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) {
        x = 1; y = 0;
        return a;
    }
    ll x1, y1;
    ll d = exgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return d;
}

ll gcdll(ll a, ll b) {
    while (b) {
        ll t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    ll a1 = 1, b1 = 0;  // current equation: x = b1 (mod a1)

    for (int i = 0; i < n; i++) {
        ll a2, b2;
        cin >> a2 >> b2;
        b2 %= a2;

        ll g = gcdll(a1, a2);

        // Need a1 * k = b2 - b1 (mod a2)
        i128 diff = (i128)b2 - b1;
        diff %= a2;
        if (diff < 0) diff += a2;

        // The problem guarantees that a solution exists
        ll m = a2 / g;
        ll k = 0;

        if (m > 1) {
            ll A = (a1 / g) % m;
            ll p, q;
            exgcd(A, m, p, q);  // A is coprime with m
            p %= m;
            if (p < 0) p += m;
            k = (ll)((i128)(diff / g) % m * p % m);
        }

        i128 lcm = (i128)(a1 / g) * a2;
        i128 x = ((i128)b1 + (i128)a1 * k) % lcm;

        a1 = (ll)lcm;
        b1 = (ll)x;
    }

    cout << b1 << "\n";
    return 0;
}
