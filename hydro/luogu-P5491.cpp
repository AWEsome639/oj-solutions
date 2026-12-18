#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// fast modular exponentiation
static ll mod_pow(ll a, ll e, ll mod) {
    ll r = 1 % mod;
    a %= mod;
    while (e > 0) {
        if (e & 1LL) r = r * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return r;
}

// Tonelli-Shanks: return one square root of n modulo odd prime p, or -1 if none
static ll mod_sqrt(ll n, ll p) {
    n %= p;
    if (n == 0) return 0;
    if (p == 2) return n;
    // Legendre symbol check
    if (mod_pow(n, (p - 1) / 2, p) != 1) return -1;
    // simple case p = 3 (mod 4)
    if (p % 4 == 3) return mod_pow(n, (p + 1) / 4, p);

    // write p - 1 = q * 2^s with q odd
    ll q = p - 1;
    int s = 0;
    while ((q & 1LL) == 0) {
        q >>= 1;
        ++s;
    }

    // find a quadratic non-residue z
    ll z = 2;
    while (mod_pow(z, (p - 1) / 2, p) != p - 1) ++z;

    ll c = mod_pow(z, q, p);
    ll x = mod_pow(n, (q + 1) / 2, p);
    ll t = mod_pow(n, q, p);
    int m = s;

    while (t != 1) {
        // find the smallest i such that t^(2^i) = 1
        int i = 1;
        ll tt = t * t % p;
        while (tt != 1) {
            tt = tt * tt % p;
            ++i;
        }
        ll b = mod_pow(c, 1LL << (m - i - 1), p);
        x = x * b % p;
        t = t * b % p * b % p;
        c = b * b % p;
        m = i;
    }
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        ll N, p;
        cin >> N >> p;
        ll a = mod_sqrt(N, p);
        if (a < 0) {
            cout << "Hola!" << '\n';
        } else {
            ll b = (p - a) % p;
            if (a == b) {
                cout << a << '\n';
            } else {
                if (a > b) swap(a, b);
                cout << a << ' ' << b << '\n';
            }
        }
    }
    return 0;
}
