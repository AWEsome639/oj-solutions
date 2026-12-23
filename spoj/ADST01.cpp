#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
static long long modpow(long long a, unsigned long long e) {
    long long r = 1;
    a %= MOD;
    while (e) {
        if (e & 1ULL) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1ULL;
    }
    return r;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    unsigned long long inv9 = (unsigned long long)modpow(9, MOD - 2);
    string out;
    while (T--) {
        unsigned long long n;
        scanf("%llu", &n);
        long long nmod = (long long)(n % (unsigned long long)MOD);
        long long p10 = modpow(10, n);
        long long geom = (p10 - 1 + MOD) % MOD * (long long)inv9 % MOD;
        long long inside = (geom - nmod + MOD) % MOD;
        long long ans = (6LL * nmod + 50LL * (long long)inv9 % MOD * inside) % MOD;
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
