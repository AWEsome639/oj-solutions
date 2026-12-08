// P1873 砍树：二分锯片高度 H，求满足 Σmax(0, h_i − H) ≥ M 的最大 H
#include <cstdio>
#include <algorithm>
using namespace std;
static int h[1000005];
int main() {
    int n; long long m;
    if (scanf("%d %lld", &n, &m) != 2) return 0;
    int mx = 0;
    for (int i = 0; i < n; ++i) { scanf("%d", &h[i]); if (h[i] > mx) mx = h[i]; }
    long long lo = 0, hi = mx, ans = 0;
    while (lo <= hi) {
        long long mid = (lo + hi) >> 1, got = 0;
        for (int i = 0; i < n; ++i) if (h[i] > mid) got += h[i] - mid;
        if (got >= m) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    printf("%lld\n", ans);
    return 0;
}
