#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
static const long long INV3 = 333333336LL;
int main() {
    unsigned long long n;
    while (scanf("%llu", &n) == 1) {
        long long p = 1, b = 2;
        unsigned long long e = n;
        while (e) {
            if (e & 1ULL) p = p * b % MOD;
            b = b * b % MOD;
            e >>= 1;
        }
        long long add = (n % 2ULL == 0ULL) ? 2LL : 1LL;
        long long ans = (p + add) % MOD * INV3 % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
