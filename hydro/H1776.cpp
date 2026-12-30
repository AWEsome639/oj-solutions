// bzoj-P2226 [SPOJ] LCMSum
// Sum_{i=1..n} lcm(i,n) = n*(S(n)+1)/2, where S(n)=Sum_{d|n} d*phi(d)
// Standard divisor-sum identity; precompute phi by sieve, then divisor sums.
#include <cstdio>
#include <vector>

const int MAXN = 1000000;
int phi[MAXN + 1];
long long S[MAXN + 1];

int main() {
    for (int i = 0; i <= MAXN; ++i) phi[i] = i;
    for (int i = 2; i <= MAXN; ++i) {
        if (phi[i] == i) {
            for (int j = i; j <= MAXN; j += i) phi[j] -= phi[j] / i;
        }
    }
    for (int d = 1; d <= MAXN; ++d) {
        long long val = (long long)d * phi[d];
        for (int n = d; n <= MAXN; n += d) S[n] += val;
    }
    int T;
    scanf("%d", &T);
    while (T--) {
        int n;
        scanf("%d", &n);
        long long ans = (long long)n * (S[n] + 1) / 2;
        printf("%lld\n", ans);
    }
    return 0;
}
