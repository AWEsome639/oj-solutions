// P1616 疯狂的采药：完全背包（每种草药可无限采）
// t ≤ 1e7，m×t ≤ 1e7；价值可达 1e11 ⇒ dp 用 long long
#include <cstdio>
#include <cstdlib>
#include <algorithm>
using namespace std;
int main() {
    int t, m;
    if (scanf("%d %d", &t, &m) != 2) return 0;
    long long *dp = (long long*)calloc((size_t)t + 1, sizeof(long long));
    if (!dp) return 0;
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        if (a > t) continue;
        for (int j = a; j <= t; ++j)          // 正序 = 完全背包
            if (dp[j - a] + b > dp[j]) dp[j] = dp[j - a] + b;
    }
    printf("%lld\n", dp[t]);
    free(dp);
    return 0;
}
