// P1614 Heartache: minimum sum of m consecutive sting values
// Read n values, slide a window of width m over them and keep the smallest sum.
// If m is zero the sum of an empty block is zero, which is the answer then.
// Pure ASCII source. C++14. n is at most 3000 and every value is positive.
#include <cstdio>

long long a[3005];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    if (m <= 0) {
        printf("0\n");
        return 0;
    }
    long long cur = 0;
    for (int i = 0; i < m && i < n; ++i) cur += a[i];
    long long best = cur;
    for (int i = m; i < n; ++i) {
        cur += a[i];
        cur -= a[i - m];
        if (cur < best) best = cur;
    }
    printf("%lld\n", best);
    return 0;
}
