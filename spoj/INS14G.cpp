#include <bits/stdc++.h>
using namespace std;
const int MOD = 1000000007;
const int MAXN = 1000000;
int fact[MAXN + 1], invfact[MAXN + 1];
long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
int C(int n, int k) {
    if (k < 0 || k > n) return 0;
    return (long long)fact[n] * invfact[k] % MOD * invfact[n - k] % MOD;
}
int main() {
    fact[0] = 1;
    for (int i = 1; i <= MAXN; ++i) fact[i] = (long long)fact[i - 1] * i % MOD;
    invfact[MAXN] = (int)modpow(fact[MAXN], MOD - 2);
    for (int i = MAXN; i >= 1; --i) invfact[i - 1] = (long long)invfact[i] * i % MOD;
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    out.reserve((size_t)T * 11);
    while (T--) {
        int n;
        scanf("%d", &n);
        int k = (n - 1) / 2;
        int ans = C(n - 1, k);
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
