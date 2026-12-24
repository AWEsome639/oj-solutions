#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll modpow(ll a, ll e, ll m) {
    ll r = 1 % m; a %= m;
    while (e > 0) {
        if (e & 1) r = (ll)((__int128)r * a % m);
        a = (ll)((__int128)a * a % m);
        e >>= 1;
    }
    return r;
}
static ll mygcd(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }
int main() {
    vector<int> primes;
    vector<bool> comp(40000, false);
    for (int i = 2; i < 40000; ++i) {
        if (!comp[i]) {
            primes.push_back(i);
            if ((ll)i * i < 40000) for (int j = i * i; j < 40000; j += i) comp[j] = true;
        }
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll A, B, K;
        scanf("%lld %lld %lld", &A, &B, &K);
        ll M = 2 * K + 1;
        ll n = M;
        ll total = 1;
        for (int pi = 0; (ll)primes[pi] * primes[pi] <= n; ++pi) {
            ll p = primes[pi];
            if (n % p != 0) continue;
            int e = 0; ll pe = 1;
            while (n % p == 0) { n /= p; ++e; pe *= p; }
            // B valuation
            ll t = B; int v = 0;
            while (v < e && t % p == 0) { t /= p; ++v; }
            ll local = 0;
            if (v >= e) {
                ll c = (e + A - 1) / A; // ceil(e/A)
                local = 1;
                for (ll i = 0; i < e - c; ++i) local *= p;
            } else {
                if (v % A == 0) {
                    ll u = v / A;
                    int me = e - v; // exponent of modulus p^(e-v)
                    ll mod = 1;
                    for (int i = 0; i < me; ++i) mod *= p;
                    ll phi = mod / p * (p - 1);
                    ll g = mygcd(A, phi);
                    ll rhs = t % mod; // t = B / p^v
                    if (modpow(rhs, phi / g, mod) == 1) {
                        local = g;
                        ll exp = (ll)v - u; // (A-1)*u
                        for (ll i = 0; i < exp; ++i) local *= p;
                    } else local = 0;
                } else local = 0;
            }
            total *= local;
            if (total == 0) break;
        }
        if (n > 1 && total > 0) {
            ll p = n; int e = 1;
            ll t = B; int v = 0;
            while (v < e && t % p == 0) { t /= p; ++v; }
            ll local = 0;
            if (v >= e) {
                ll c = (e + A - 1) / A;
                local = 1;
                for (ll i = 0; i < e - c; ++i) local *= p;
            } else {
                if (v % A == 0) {
                    ll u = v / A;
                    int me = e - v;
                    ll mod = 1;
                    for (int i = 0; i < me; ++i) mod *= p;
                    ll phi = mod / p * (p - 1);
                    ll g = mygcd(A, phi);
                    ll rhs = t % mod;
                    if (modpow(rhs, phi / g, mod) == 1) {
                        local = g;
                        ll exp = (ll)v - u;
                        for (ll i = 0; i < exp; ++i) local *= p;
                    }
                }
            }
            total *= local;
        }
        printf("%lld\n", total);
    }
    return 0;
}
