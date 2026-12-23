#include <bits/stdc++.h>
using namespace std;
static const int MOD = 1000000007;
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
static vector<long long> polyMul(const vector<long long> &A, const vector<long long> &B, int M) {
    vector<long long> C(M + 1, 0);
    for (int i = 0; i <= M; ++i) {
        if (!A[i]) continue;
        long long ai = A[i];
        int lim = M - i;
        for (int j = 0; j <= lim; ++j) {
            if (!B[j]) continue;
            C[i + j] = (C[i + j] + ai * B[j]) % MOD;
        }
    }
    return C;
}
int main() {
    long long fact[51], invfact[51], inv[51];
    fact[0] = 1;
    for (int i = 1; i <= 50; ++i) fact[i] = fact[i - 1] * i % MOD;
    invfact[50] = modpow(fact[50], MOD - 2);
    for (int i = 49; i >= 0; --i) invfact[i] = invfact[i + 1] * (i + 1) % MOD;
    for (int i = 1; i <= 50; ++i) inv[i] = modpow(i, MOD - 2);
    int N, M, K;
    string out;
    while (scanf("%d %d %d", &N, &M, &K) == 3) {
        vector<long long> p(N + 1, 0);
        for (int i = 1; i <= N; ++i) {
            vector<long long> A(M + 1);
            for (int t = 0; t <= M; ++t) A[t] = modpow(invfact[t], i);
            vector<long long> res(M + 1, 0), base = A;
            res[0] = 1;
            int e = K;
            while (e > 0) {
                if (e & 1) res = polyMul(res, base, M);
                e >>= 1;
                if (e) base = polyMul(base, base, M);
            }
            p[i] = modpow(fact[M], i) * res[M] % MOD;
        }
        vector<long long> es(N + 1, 0);
        es[0] = 1;
        for (int n = 1; n <= N; ++n) {
            long long s = 0;
            for (int i = 1; i <= n; ++i) {
                long long term = es[n - i] * p[i] % MOD;
                if (i & 1) s += term; else s -= term;
                s %= MOD;
            }
            s %= MOD;
            if (s < 0) s += MOD;
            es[n] = s * inv[n] % MOD;
        }
        long long ans = fact[N] * es[N] % MOD;
        out += to_string((int)ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
