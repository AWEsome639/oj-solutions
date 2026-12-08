// Luogu P4956 - Davor (COCI 2017/2018 contest 6).
// One week saves 7X + 21K, so 52 weeks give 364X + 1092K exactly equal to N.
// The statement wants the largest X (and thus the smallest K), with X <= 100.
#include <cstdio>

int main() {
    long long n = 0;
    if (scanf("%lld", &n) != 1) return 0;
    for (int x = 100; x >= 1; --x) {
        long long rest = n - 364LL * x;
        if (rest <= 0) continue;
        if (rest % 1092 != 0) continue;
        long long k = rest / 1092;
        if (k >= 1) {
            printf("%d\n%lld\n", x, k);
            return 0;
        }
    }
    return 0;
}
