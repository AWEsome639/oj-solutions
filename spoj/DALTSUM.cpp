#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    long long mx = LLONG_MIN;
    for (int i = 0; i < n; ++i) {
        long long x;
        scanf("%lld", &x);
        if (x > mx) mx = x;
    }
    long long p = 1, b = 2;
    int e = n - 1;
    while (e > 0) {
        if (e & 1) p = p * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    long long v = mx % MOD;
    if (v < 0) v += MOD;
    printf("%lld\n", v * p % MOD);
    return 0;
}
