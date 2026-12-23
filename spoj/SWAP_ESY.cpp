#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
static long long modpow(long long a, long long e) {
    long long r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    const long long inv6 = 166666668LL;
    string out;
    while (T--) {
        long long n, k;
        scanf("%lld %lld", &n, &k);
        long long ans;
        if (n == 1) {
            ans = (k % MOD) * (k % MOD) % MOD;
        } else if (k == 1) {
            ans = 1;
        } else if (k == 2) {
            ans = (modpow(2, n + 2) - (n % MOD) - 3) % MOD;
            if (ans < 0) ans += MOD;
            if (ans < 0) ans += MOD;
        } else { // n == 2 by constraint
            long long k1 = (k % MOD) * ((k + 1) % MOD) % MOD;
            long long t = (2 * k1 % MOD - 1 + MOD) % MOD;
            ans = k1 * t % MOD * inv6 % MOD;
        }
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
