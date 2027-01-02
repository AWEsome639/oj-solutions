#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 998244353;
static long long pw(long long b, long long e) {
    long long r = 1 % MOD; b %= MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<int> A(N + 1);
    for (int i = 1; i <= N; i++) scanf("%d", &A[i]);
    vector<long long> fact(N + 1), invfact(N + 1);
    fact[0] = 1;
    for (int i = 1; i <= N; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[N] = pw(fact[N], MOD - 2);
    for (int i = N; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;

    vector<int> ts;
    bool ok = true;
    int i = 1;
    while (i <= N) {
        int j = i;
        while (j <= N && A[j] == A[i]) j++;
        int L = j - i;
        if (L % 2 == 0) ok = false;
        else if (A[i] != (i % 2)) ok = false;
        else ts.push_back((L - 1) / 2);
        i = j;
    }
    if (!ok) { printf("0\n"); return 0; }
    long long T = 0, ans = 1, sumt = 0;
    for (size_t k = 0; k < ts.size(); k++) {
        long long t = ts[k];
        T += t;
        ans = ans * fact[2 * t] % MOD;
        ans = ans * invfact[t] % MOD;
        ans = ans * invfact[t] % MOD;
        sumt += t;
    }
    ans = ans * fact[T] % MOD;
    ans = ans * pw(pw(2, sumt), MOD - 2) % MOD;
    printf("%lld\n", ans % MOD);
    return 0;
}
