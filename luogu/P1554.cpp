// P1554 Dream counting (digit statistics over [M, N])
// For every integer from M to N, split it into decimal digits and add one
// to that digit counter. Finally print how many times 0..9 appeared.
// Pure ASCII source. C++14. N-M is at most 5e5, M and N fit in int.
#include <cstdio>

long long cnt[10];

int main() {
    long long m, n;
    if (scanf("%lld %lld", &m, &n) != 2) return 0;
    for (long long v = m; v <= n; ++v) {
        long long t = v;
        if (t == 0) {
            cnt[0]++;
            continue;
        }
        while (t > 0) {
            cnt[t % 10]++;
            t /= 10;
        }
    }
    for (int d = 0; d < 10; ++d) {
        if (d) printf(" ");
        printf("%lld", cnt[d]);
    }
    printf("\n");
    return 0;
}
