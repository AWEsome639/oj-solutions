// LOJ 10148 「一本通 5.1 例 2」能量项链 (NOIP 2006)
// 环形石子/矩阵链: 破环成链, 区间 DP
// f[i][j] = 聚合珠子 i..j 的最大能量, f[i][j] = max_k f[i][k]+f[k+1][j]+a[i]*a[k+1]*a[j+1]
// 答案 = max_{i=1..n} f[i][i+n-1], O(n^3)
#include <cstdio>
#include <algorithm>
using namespace std;

static long long a[210], f[210][210];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) {
        scanf("%lld", &a[i]);
        a[i + n] = a[i];
    }
    int m = 2 * n - 1;  // 珠子编号 1..m, 珠子 i 用 (a[i], a[i+1]), a 最远用到 a[2n]
    for (int len = 1; len < n; ++len) {          // 段内珠子数 len+1
        for (int i = 1; i + len <= m; ++i) {
            int j = i + len;
            long long best = 0;
            for (int k = i; k < j; ++k) {
                long long cand = f[i][k] + f[k + 1][j] + a[i] * a[k + 1] * a[j + 1];
                if (cand > best) best = cand;
            }
            f[i][j] = best;
        }
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i) {
        long long cand = f[i][i + n - 1];
        if (cand > ans) ans = cand;
    }
    printf("%lld\n", ans);
    return 0;
}
