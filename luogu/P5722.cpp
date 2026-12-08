// Luogu P5722 - Sum of the series 1 + 2 + ... + n.
// The statement forbids the closed formula, so accumulate in a plain loop.
// Constraints: 1 <= n <= 100, the answer fits in a 64-bit integer.
#include <cstdio>

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    long long sum = 0;
    for (int i = 1; i <= n; ++i) {
        sum += i;
    }
    printf("%lld\n", sum);
    return 0;
}
