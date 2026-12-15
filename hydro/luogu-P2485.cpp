#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

// Compute (base ^ exp) modulo mod.
ll mod_pow(ll base, ll exp, ll mod) {
    ll result = 1 % mod;
    base %= mod;

    while (exp > 0) {
        if (exp & 1) {
            result = result * base % mod;
        }
        base = base * base % mod;
        exp >>= 1;
    }

    return result;
}

// Solve y ^ x == z (mod p), where p is prime.
// Return the smallest non-negative x, or -1 if no solution exists.
ll baby_giant(ll y, ll z, ll p) {
    y %= p;
    z %= p;

    if (z == 1) {
        return 0;
    }

    if (y == 0) {
        if (z == 0) {
            return 1;
        }
        return -1;
    }

    ll m = 1;
    while (m * m < p) {
        ++m;
    }

    // Baby steps: store y^j for 0 <= j < m.
    map<ll, ll> baby;
    ll cur = 1;

    for (ll j = 0; j < m; ++j) {
        if (baby.find(cur) == baby.end()) {
            baby[cur] = j;
        }
        cur = cur * y % p;
    }

    // Giant steps: check z * (y^(-m))^i.
    ll ym = mod_pow(y, m, p);
    ll inv = mod_pow(ym, p - 2, p);

    cur = z;

    for (ll i = 0; i <= m; ++i) {
        map<ll, ll>::iterator it = baby.find(cur);

        if (it != baby.end()) {
            return i * m + it->second;
        }

        cur = cur * inv % p;
    }

    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T, K;
    cin >> T >> K;

    while (T--) {
        ll y, z, p;
        cin >> y >> z >> p;

        if (K == 1) {
            cout << mod_pow(y, z, p) << '\n';
        } else if (K == 2) {
            ll yy = y % p;
            ll zz = z % p;

            if (yy == 0) {
                if (zz == 0) {
                    cout << 0 << '\n';
                } else {
                    cout << "Orz, I cannot find x!\n";
                }
            } else {
                ll ans = zz * mod_pow(yy, p - 2, p) % p;
                cout << ans << '\n';
            }
        } else {
            ll ans = baby_giant(y, z, p);

            if (ans == -1) {
                cout << "Orz, I cannot find x!\n";
            } else {
                cout << ans << '\n';
            }
        }
    }

    return 0;
}
