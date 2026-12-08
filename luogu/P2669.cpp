// Luogu P2669 - Gold coins (NOIP 2015 junior).
// For v = 1,2,3,... the knight earns v coins per day for v days in a row.
// Sum the income over the first n days. Constraint: n <= 10000.
#include <cstdio>

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    long long total = 0;
    int day = 0;
    for (int v = 1; day < n; ++v) {
        for (int t = 0; t < v && day < n; ++t) {
            total += v;
            ++day;
        }
    }
    printf("%lld\n", total);
    return 0;
}
