#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1; ll g = exgcd(b, a % b, x1, y1);
    x = y1; y = x1 - (a / b) * y1;
    return g;
}

ll modinv(ll a, ll mod) {
    ll x, y; exgcd(a, mod, x, y);
    x %= mod; if (x < 0) x += mod;
    return x;
}

ll powmod(ll a, ll b, ll mod) {
    ll r = 1 % mod; a %= mod;
    while (b) { if (b & 1) r = r * a % mod; a = a * a % mod; b >>= 1; }
    return r;
}

struct PrimePower {
    ll q, M, e;
    vector<ll> fact; // factorial with q factors removed, mod M
    vector<ll> ve;  // exponent of q in factorial
    void build(int maxC) {
        fact.resize(maxC + 1);
        ve.resize(maxC + 1);
        fact[0] = 1 % M;
        ve[0] = 0;
        for (int i = 1; i <= maxC; i++) {
            int x = i;
            int cnt = 0;
            while (x % q == 0) { x /= q; cnt++; }
            fact[i] = fact[i - 1] * (x % M) % M;
            ve[i] = ve[i - 1] + cnt;
        }
    }
    ll comb(ll n, ll k) {
        if (k < 0 || k > n) return 0;
        ll v = ve[n] - ve[k] - ve[n - k];
        ll res = fact[n] * modinv(fact[k], M) % M;
        res = res * modinv(fact[n - k], M) % M;
        res = res * powmod(q, v, M) % M;
        return res;
    }
};

int main() {
    int n; ll p;
    scanf("%d %lld", &n, &p);
    if (p == 1) { printf("0\n"); return 0; }
    vector<ll> x(n), c(n);
    int maxC = 0;
    for (int i = 0; i < n; i++) scanf("%lld", &x[i]);
    for (int i = 0; i < n; i++) { scanf("%lld", &c[i]); maxC = max(maxC, (int)c[i]); }

    vector<PrimePower> mods;
    ll tmp = p;
    for (ll q = 2; q * q <= tmp; q++) {
        if (tmp % q == 0) {
            PrimePower pp; pp.q = q; pp.M = 1; pp.e = 0;
            while (tmp % q == 0) { tmp /= q; pp.M *= q; pp.e++; }
            pp.build(maxC);
            mods.push_back(pp);
        }
    }
    if (tmp > 1) {
        PrimePower pp; pp.q = tmp; pp.M = tmp; pp.e = 1;
        pp.build(maxC);
        mods.push_back(pp);
    }

    // product modulo each prime power
    vector<ll> res(mods.size(), 1 % p);
    for (int i = 0; i < n; i++) {
        for (size_t j = 0; j < mods.size(); j++) {
            res[j] = res[j] * mods[j].comb(c[i], x[i]) % mods[j].M;
        }
    }

    // CRT
    ll ans = 0, M = 1;
    for (size_t j = 0; j < mods.size(); j++) {
        ll Mi = p / mods[j].M;
        ll inv = modinv(Mi % mods[j].M, mods[j].M);
        ans = (ans + res[j] * Mi % p * inv % p) % p;
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(n * omega(p) * maxC), Memory: O(omega(p) * maxC)
