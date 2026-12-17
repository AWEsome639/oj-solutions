#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll mod_pow(ll a, ll e, ll mod) {
    ll res = 1 % mod;
    a %= mod;
    while (e > 0) {
        if (e & 1) res = res * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return res;
}

// Find the smallest n >= 0 such that a^n = h (mod p).
// Here p is prime and a is non-zero modulo p.
ll discrete_log(ll a, ll h, ll p) {
    if (h % p == 1) return 0;

    ll order_limit = p - 1;
    ll m = (ll)sqrt((long double)order_limit);
    while (m * m < order_limit) ++m;
    while (m > 1 && (m - 1) * (m - 1) >= order_limit) --m;

    unordered_map<ll, ll> baby;
    baby.reserve((size_t)(m * 2 + 10));

    ll cur = 1;
    for (ll j = 0; j < m; ++j) {
        if (baby.find(cur) == baby.end()) baby[cur] = j;
        cur = cur * a % p;
    }

    ll inv_a = mod_pow(a, p - 2, p);
    ll step = mod_pow(inv_a, m, p);
    cur = h % p;

    for (ll i = 0; i <= m; ++i) {
        auto it = baby.find(cur);
        if (it != baby.end()) {
            ll n = i * m + it->second;
            if (n <= p - 2) return n;
        }
        cur = cur * step % p;
    }

    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        ll p, a, b, x1, t;
        cin >> p >> a >> b >> x1 >> t;

        if (x1 == t) {
            cout << 1 << '\n';
            continue;
        }

        if (a == 0) {
            cout << (b == t ? 2 : -1) << '\n';
            continue;
        }

        if (a == 1) {
            if (b == 0) {
                cout << -1 << '\n';
                continue;
            }

            ll diff = (t - x1 + p) % p;
            ll inv_b = mod_pow(b, p - 2, p);
            ll k = diff * inv_b % p;
            cout << k + 1 << '\n';
            continue;
        }

        // Fixed point c satisfies c = a*c + b (mod p).
        ll one_minus_a = (1 - a + p) % p;
        ll c = b * mod_pow(one_minus_a, p - 2, p) % p;

        if (x1 == c) {
            cout << -1 << '\n';
            continue;
        }

        ll d = (t - c + p) % p;
        if (d == 0) {
            cout << -1 << '\n';
            continue;
        }

        ll y1 = (x1 - c + p) % p;
        ll target = d * mod_pow(y1, p - 2, p) % p;

        ll n = discrete_log(a, target, p);
        if (n == -1) {
            cout << -1 << '\n';
        } else {
            cout << n + 1 << '\n';
        }
    }

    return 0;
}
