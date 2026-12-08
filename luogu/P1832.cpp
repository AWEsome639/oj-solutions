// P1832 A+B Problem（再升级）：把 n 拆成若干个素数之和的方案数（不计顺序）
// = 完全背包：面额取所有 ≤n 的素数
#include <cstdio>
static int isp[1005];
static long long dp[1005];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 2; i <= n; ++i) isp[i] = 1;
    for (int i = 2; i * i <= n; ++i)
        if (isp[i]) for (int j = i * i; j <= n; j += i) isp[j] = 0;
    dp[0] = 1;
    for (int p = 2; p <= n; ++p) {
        if (!isp[p]) continue;
        for (int i = p; i <= n; ++i) dp[i] += dp[i - p];
    }
    printf("%lld\n", dp[n]);
    return 0;
}
