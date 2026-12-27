#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;

// Count rooted unlabeled trees with N nodes (OEIS A000081) mod 1e9+7.
// T(x) = x * exp(sum_{k>=1} T(x^k)/k). With S[k] = sum_{d|k} d*T[d]:
// T[n] = (1/(n-1)) * sum_{k=1}^{n-1} S[k] * T[n-k].
// Maintain S[k] by adding n*T[n] to multiples of n once T[n] is known. O(N^2).
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    if (N == 1) { puts("1"); return 0; }
    vector<long long> inv(N + 1, 1), T(N + 1, 0), S(N + 1, 0);
    for (int i = 2; i <= N; ++i) inv[i] = MOD - (MOD / i) * inv[MOD % i] % MOD;
    T[1] = 1;
    for (int k = 1; k <= N - 1; ++k) S[k] = 1; // contribution of d=1: 1*T[1]
    for (int n = 2; n <= N; ++n) {
        long long sum = 0;
        for (int k = 1; k <= n - 1; ++k) sum = (sum + S[k] * T[n - k]) % MOD;
        T[n] = sum * inv[n - 1] % MOD;
        long long add = (long long)n * T[n] % MOD;
        for (int k = n; k <= N - 1; k += n) S[k] = (S[k] + add) % MOD;
    }
    printf("%lld\n", T[N]);
    return 0;
}
