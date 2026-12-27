#include <bits/stdc++.h>
using namespace std;

const long long MOD = 999911659;
const long long PHI = MOD - 1;
const int primes[4] = {2, 3, 4679, 35617};

long long modpow(long long a, long long e, long long m) {
    long long r = 1 % m;
    a %= m;
    while (e > 0) {
        if (e & 1) r = (__int128)r * a % m;
        a = (__int128)a * a % m;
        e >>= 1;
    }
    return r;
}

long long fact[40000], invfact[40000];

long long C_small(long long n, long long k, long long p) {
    if (k < 0 || k > n) return 0;
    return fact[n] * invfact[k] % p * invfact[n - k] % p;
}

long long lucas(long long n, long long k, long long p) {
    if (k == 0) return 1;
    return C_small(n % p, k % p, p) * lucas(n / p, k / p, p) % p;
}

long long calc_mod_p(long long n, long long p) {
    fact[0] = 1;
    for (int i = 1; i < p; ++i) fact[i] = fact[i - 1] * i % p;
    invfact[p - 1] = modpow(fact[p - 1], p - 2, p);
    for (int i = p - 2; i >= 0; --i) invfact[i] = invfact[i + 1] * (i + 1) % p;
    long long res = 0;
    for (long long d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            res = (res + lucas(n, d, p)) % p;
            if (d * d != n) {
                res = (res + lucas(n, n / d, p)) % p;
            }
        }
    }
    return res;
}

long long crt(const vector<long long>& r, const vector<long long>& m) {
    long long M = 1;
    for (long long x : m) M *= x;
    long long ans = 0;
    for (int i = 0; i < (int)r.size(); ++i) {
        long long Mi = M / m[i];
        long long t = modpow(Mi, m[i] - 2, m[i]);
        ans = (ans + (__int128)r[i] * Mi % M * t) % M;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n, g;
    cin >> n >> g;
    if (g % MOD == 0) {
        cout << 0 << '\n';
        return 0;
    }
    vector<long long> rem, mods;
    for (int p : primes) {
        rem.push_back(calc_mod_p(n, p));
        mods.push_back(p);
    }
    long long E = crt(rem, mods);
    cout << modpow(g, E, MOD) << '\n';
    return 0;
}
