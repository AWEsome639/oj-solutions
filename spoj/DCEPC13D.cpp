#include <bits/stdc++.h>
using namespace std;

static long long modpow(long long a, long long e, long long mod) {
    long long r = 1 % mod; a %= mod;
    while (e > 0) {
        if (e & 1) r = r * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return r;
}

static long long comb_small(long long n, long long r, long long p,
                            vector<long long>& fact, vector<long long>& invfact) {
    if (r < 0 || r > n) return 0;
    return fact[n] * invfact[r] % p * invfact[n - r] % p;
}

static long long lucas(long long N, long long R, long long p,
                       vector<long long>& fact, vector<long long>& invfact) {
    long long res = 1 % p;
    while (N > 0 || R > 0) {
        long long ni = N % p, ri = R % p;
        if (ri > ni) return 0;
        res = res * comb_small(ni, ri, p, fact, invfact) % p;
        N /= p; R /= p;
    }
    return res;
}

static long long extgcd(long long a, long long b, long long& x, long long& y) {
    if (b == 0) { x = 1; y = 0; return a; }
    long long x1, y1;
    long long g = extgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

static long long modinv(long long a, long long m) {
    long long x, y;
    extgcd(a, m, x, y);
    return ((x % m) + m) % m;
}

int main() {
    const long long primes[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47};
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long N, R, M;
        if (scanf("%lld %lld %lld", &N, &R, &M) != 3) {
            printf("0\n");
            continue;
        }
        if (M == 1) { printf("0\n"); continue; }
        long long mm = M;
        vector<long long> fac;
        for (long long q : primes) {
            if (mm % q == 0) {
                fac.push_back(q);
                mm /= q;
            }
        }
        // square-free by statement; any leftover >1 is not expected.
        vector<long long> a;
        for (long long p : fac) {
            vector<long long> fact(p), invfact(p);
            fact[0] = 1;
            for (long long i = 1; i < p; i++) fact[i] = fact[i - 1] * i % p;
            invfact[p - 1] = modpow(fact[p - 1], p - 2, p);
            for (long long i = p - 2; i >= 0; i--) invfact[i] = invfact[i + 1] * (i + 1) % p;
            a.push_back(lucas(N, R, p, fact, invfact));
        }
        // CRT over pairwise coprime prime factors.
        long long x = 0;
        for (size_t i = 0; i < fac.size(); i++) {
            long long Mi = M / fac[i];
            long long ti = modinv(Mi % fac[i], fac[i]);
            x = (x + a[i] * Mi % M * ti) % M;
        }
        printf("%lld\n", x);
    }
    return 0;
}
