#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
static long long modpow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long M, R;
        scanf("%lld %lld", &M, &R);
        long long p = modpow(M, R);
        long long num = (p - 1 + MOD) % MOD;
        long long inv = modpow(M - 1, MOD - 2);
        long long ans = (num * inv % MOD - R % MOD + MOD) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
