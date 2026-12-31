#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 998244353;
// ARC172 B - AtCoder Language
// All K-subsequences are distinct iff s_i != s_j for every pair with
// j - i <= N - K. Hence position i has L - min(i-1, N-K) choices.
int main() {
    long long N, K, L;
    if (!(cin >> N >> K >> L)) return 0;
    long long d = N - K;
    long long ans = 1 % MOD;
    for (long long i = 1; i <= N; i++) {
        long long m = (i - 1 < d) ? (i - 1) : d;
        long long c = (L - m) % MOD;
        if (L - m <= 0) { ans = 0; break; }
        ans = ans * c % MOD;
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
