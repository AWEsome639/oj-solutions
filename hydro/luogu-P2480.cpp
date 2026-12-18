#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll MOD = 999911659LL;  /* output modulus, a prime */
const ll M = 999911658LL;    /* MOD - 1 = 2 * 3 * 4679 * 35617 */
ll mods[4] = {2, 3, 4679, 35617};

ll n, g;
ll fac[40005];

ll power(ll a, ll b, ll m) {
    ll r = 1 % m;
    a %= m;
    while (b > 0) {
        if (b & 1) r = r * a % m;
        a = a * a % m;
        b >>= 1;
    }
    return r;
}

/* fill factorial table modulo m (m prime) */
void build(ll m) {
    fac[0] = 1 % m;
    for (ll i = 1; i <= m; i++) fac[i] = fac[i - 1] * i % m;
}

ll comb(ll a, ll b, ll m) {
    if (b > a) return 0;
    return fac[a] * power(fac[b] * fac[a - b] % m, m - 2, m) % m;
}

ll lucas(ll a, ll b, ll m) {
    if (b == 0) return 1 % m;
    return comb(a % m, b % m, m) * lucas(a / m, b / m, m) % m;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> g;
    if (g % MOD == 0) {
        cout << 0 << "\n";
        return 0;
    }
    /* enumerate divisors of n */
    vector<ll> divs;
    for (ll i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            divs.push_back(i);
            if (i * i != n) divs.push_back(n / i);
        }
    }
    /* residue of the exponent modulo each prime factor of MOD - 1 */
    ll res[4];
    for (int k = 0; k < 4; k++) {
        ll m = mods[k];
        build(m);
        ll s = 0;
        for (size_t i = 0; i < divs.size(); i++) {
            s = (s + lucas(n, divs[i], m)) % m;
        }
        res[k] = s;
    }
    /* CRT combine into exponent modulo MOD - 1 */
    ll e = 0;
    for (int k = 0; k < 4; k++) {
        ll m = mods[k];
        ll Mi = M / m;
        ll inv = power(Mi % m, m - 2, m);
        e = (e + res[k] % M * (Mi % M) % M * inv % M) % M;
    }
    cout << power(g, e, MOD) << "\n";
    return 0;
}
