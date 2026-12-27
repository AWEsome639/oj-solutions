#include <bits/stdc++.h>
// Frog Meeting Problem
// Solve (m - n) * t ≡ (y - x) mod L

using namespace std;
typedef long long ll;

// Extended Euclidean Algorithm
ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) {
        x = 1; y = 0;
        return a;
    }
    ll d = exgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return d;
}

// Modular inverse of a mod m, assuming gcd(a, m) == 1
ll modinv(ll a, ll m) {
    ll x, y;
    ll g = exgcd(a, m, x, y);
    if (g != 1) return -1; // No inverse
    x %= m;
    if (x < 0) x += m;
    return x;
}

int main() {
    ll x, y, m, n, L;
    cin >> x >> y >> m >> n >> L;
    ll a = m - n;
    ll b = y - x;
    if (a < 0) a = -a, b = -b;
    // Solve a * t ≡ b mod L
    ll d = __gcd(a, L);
    if (b % d != 0) {
        cout << "Impossible" << endl;
        return 0;
    }
    // Reduce equation: (a/d) * t ≡ (b/d) mod (L/d)
    a /= d;
    b /= d;
    L /= d;
    ll inv = modinv(a, L);
    if (inv == -1) {
        cout << "Impossible" << endl;
        return 0;
    }
    ll t = (inv * ((b % L + L) % L)) % L;
    cout << t << endl;
    return 0;
}
