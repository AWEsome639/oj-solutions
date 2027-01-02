#include <bits/stdc++.h>
using namespace std;
const long long MOD = 998244353;
long long pw(long long a, long long b) {
    long long r = 1 % MOD; a %= MOD;
    while (b > 0) { if (b & 1) r = r * a % MOD; a = a * a % MOD; b >>= 1; }
    return r;
}
int main() {
    int n; scanf("%d", &n);
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    long long invn = pw(n, MOD - 2);
    long long R = 0, dp = 0;
    for (int i = n; i >= 0; i--) {
        dp = R % MOD * invn % MOD;
        if (i >= 1) R = (R + a[i] + dp) % MOD;
    }
    printf("%lld\n", dp % MOD);
    return 0;
}
