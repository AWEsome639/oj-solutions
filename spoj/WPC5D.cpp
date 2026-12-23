#include <bits/stdc++.h>
using namespace std;
static const int MOD = 1000000007;
static long long modpow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    out.reserve((size_t)T * 11);
    const long long INV2 = 500000004LL;
    while (T--) {
        long long n, k;
        scanf("%lld %lld", &n, &k);
        long long ans;
        if (k == 1) ans = 0;
        else {
            long long m = n - 1;
            long long a = modpow(k % MOD, m);
            long long b = modpow((k - 2) % MOD, m);
            long long even = (a + b) % MOD * INV2 % MOD;
            ans = even * ((k - 1) % MOD) % MOD;
        }
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
