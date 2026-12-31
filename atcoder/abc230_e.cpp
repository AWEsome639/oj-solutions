#include <cstdio>

int main() {
    long long N;
    if (scanf("%lld", &N) != 1) return 0;
    long long ans = 0;
    for (long long i = 1; i <= N;) {
        long long v = N / i;
        long long j = N / v;
        ans += v * (j - i + 1);
        i = j + 1;
    }
    printf("%lld\n", ans);
    return 0;
}
