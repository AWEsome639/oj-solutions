#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1234567891LL;
long long fact[135];

long long modpow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

long long lagrange(const vector<long long> &y, long long x) {
    int d = (int)y.size() - 1;
    x %= MOD;
    if (x >= 0 && x <= d) return y[(int)x];
    vector<long long> pre(d + 2), suf(d + 2);
    pre[0] = 1;
    for (int i = 0; i <= d; i++) pre[i + 1] = pre[i] * ((x - i + MOD) % MOD) % MOD;
    suf[d + 1] = 1;
    for (int i = d; i >= 0; i--) suf[i] = suf[i + 1] * ((x - i + MOD) % MOD) % MOD;
    long long ans = 0;
    for (int i = 0; i <= d; i++) {
        long long num = pre[i] * suf[i + 1] % MOD;
        long long den = fact[i] * fact[d - i] % MOD;
        if ((d - i) & 1) den = (MOD - den) % MOD;
        ans = (ans + y[i] * num % MOD * modpow(den, MOD - 2)) % MOD;
    }
    return ans;
}

int main() {
    fact[0] = 1;
    for (int i = 1; i < 135; i++) fact[i] = fact[i - 1] * i % MOD;
    int T;
    scanf("%d", &T);
    while (T--) {
        long long k, a, n, d;
        scanf("%lld%lld%lld%lld", &k, &a, &n, &d);
        int D = (int)k + 2;
        vector<long long> S(D + 1, 0), P(D + 1, 0);
        for (int j = 1; j <= D; j++) {
            S[j] = (S[j - 1] + modpow(j, k)) % MOD;
            P[j] = (P[j - 1] + S[j]) % MOD;
        }
        int Rdeg = D + 1;
        vector<long long> R(Rdeg + 1, 0);
        for (int t = 0; t <= Rdeg; t++) {
            long long sum = 0;
            for (int i = 0; i <= t; i++) {
                long long x = (a + (long long)i * d) % MOD;
                sum = (sum + lagrange(P, x)) % MOD;
            }
            R[t] = sum;
        }
        printf("%lld\n", lagrange(R, n));
    }
    return 0;
}
// Time: O(T k^2), Memory: O(k)
