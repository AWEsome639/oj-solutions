#include <bits/stdc++.h>
using namespace std;
const long long MOD = 998244353;
long long pw(long long b, long long e) {
    long long r = 1 % MOD;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}
long long inv2 = (MOD + 1) / 2;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long a1, a2, a3;
        scanf("%lld %lld %lld", &a1, &a2, &a3);
        if (a1 > a2) { long long tmp = a1; a1 = a2; a2 = tmp; }
        long long m = max(a1, a2);
        if (a3 != m && a3 != m + 1) { printf("0\n"); continue; }
        long long L = pw(10, a1 - 1);
        long long K = pw(9, 1) * pw(10, m - 1) % MOD;
        long long R = (a1 < m) ? (pw(10, a1) - 1 + MOD) % MOD : K;
        long long cnt = (R - L + 1) % MOD;
        if (cnt < 0) cnt += MOD;
        long long low = (cnt % MOD) * K % MOD;
        long long tri = (L + R) % MOD * cnt % MOD * inv2 % MOD;
        low = (low - tri + MOD) % MOD;
        long long total = (9 * pw(10, a1 - 1) % MOD) * (9 * pw(10, a2 - 1) % MOD) % MOD;
        long long ans;
        if (a3 == m) ans = low;
        else ans = (total - low + MOD) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
