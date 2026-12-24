#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 100000007LL;
static long long modpow(long long a, long long e) {
    long long r = 1; a %= MOD;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        int n;
        scanf("%d", &n);
        long long sum = 0;
        for (int i = 0; i < n; ++i) {
            long long x;
            scanf("%lld", &x);
            sum = (sum + x % MOD) % MOD;
        }
        long long ans = sum * modpow(2, n - 1) % MOD;
        out += "Case " + to_string(tc) + ": " + to_string(ans) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
