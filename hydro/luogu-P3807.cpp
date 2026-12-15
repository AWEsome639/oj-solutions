#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static ll mod_p;          // current prime modulus
static vector<ll> fact;   // factorials mod p, indices 0..p-1

ll mod_pow(ll b, ll e) {
    ll r = 1 % mod_p;
    b %= mod_p;
    while (e > 0) {
        if (e & 1LL) r = r * b % mod_p;
        b = b * b % mod_p;
        e >>= 1;
    }
    return r;
}

// C(a, b) mod p, valid only when 0 <= a < p
ll comb_small(int a, int b) {
    if (b < 0 || b > a) return 0;
    ll den = fact[b] * fact[a - b] % mod_p;
    return fact[a] * mod_pow(den, mod_p - 2) % mod_p;
}

// Lucas theorem
ll lucas(ll a, ll b) {
    ll res = 1 % mod_p;
    while (a > 0 || b > 0) {
        int ai = (int)(a % mod_p);
        int bi = (int)(b % mod_p);
        if (bi > ai) return 0;
        res = res * comb_small(ai, bi) % mod_p;
        a /= mod_p;
        b /= mod_p;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        ll n, m;
        cin >> n >> m >> mod_p;
        fact.assign((size_t)mod_p, 1);
        for (int i = 1; i < mod_p; i++)
            fact[i] = fact[i - 1] * i % mod_p;
        cout << lucas(n + m, n) << "\n";
    }
    return 0;
}
