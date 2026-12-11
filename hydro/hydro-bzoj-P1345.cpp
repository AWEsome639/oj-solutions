#include <cstdio>
#include <algorithm>

// The minimum total cost equals the sum of max(a[i-1], a[i]) over all
// adjacent pairs: every pair boundary must be paid at least its larger
// endpoint, and merging left to right attains exactly this bound.
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    long long ans = 0;
    int prev = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        if (scanf("%d", &x) != 1) return 0;
        if (i > 0) ans += std::max(prev, x);
        prev = x;
    }
    printf("%lld\n", ans);
    return 0;
}
