#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static long long modpow(long long a, long long e, long long mod) {
    long long r = 1 % mod;
    a %= mod;
    while (e) {
        if (e & 1) r = r * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return r;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        unsigned long long N, K;
        long long p;
        scanf("%llu %llu %lld", &N, &K, &p);
        vector<long long> fact(p), invfact(p);
        fact[0] = 1;
        for (long long i = 1; i < p; ++i) fact[i] = fact[i - 1] * i % p;
        invfact[p - 1] = modpow(fact[p - 1], p - 2, p);
        for (long long i = p - 1; i >= 1; --i) invfact[i - 1] = invfact[i] * i % p;
        unsigned long long n = N + 1, k = K + 1;
        long long res = 1 % p;
        while (n > 0 || k > 0) {
            long long ni = (long long)(n % (unsigned long long)p);
            long long ki = (long long)(k % (unsigned long long)p);
            if (ki > ni) { res = 0; break; }
            res = res * fact[ni] % p;
            res = res * invfact[ki] % p;
            res = res * invfact[ni - ki] % p;
            n /= (unsigned long long)p;
            k /= (unsigned long long)p;
        }
        printf("%lld\n", res);
    }
    return 0;
}
