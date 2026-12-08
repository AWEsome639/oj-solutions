// LOJ 10180 「一本通 5.5 练习 1」烽火传递
// dp[i]：第 i 座烽火台发信号时，覆盖前 i 座的最小总代价；0 号为虚拟哨兵 dp[0]=0。
// 连续 m 座至少一座发信号 ⇔ dp[i] = a_i + min(dp[j])，j ∈ [i-m, i-1]。
// 窗口最小值用单调队列维护，O(n)。
// 结尾：最后 m 座里至少一座发信号，答案 = min(dp[n-m+1 .. n])。
#include <cstdio>
#include <algorithm>

static int n, m;
static int a[200005];
static long long dp[200005];
static int q[200005];

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);

    int head = 0, tail = 0;
    dp[0] = 0;
    q[tail++] = 0;
    for (int i = 1; i <= n; i++) {
        while (head < tail && q[head] < i - m) head++;
        dp[i] = dp[q[head]] + a[i];
        while (head < tail && dp[q[tail - 1]] >= dp[i]) tail--;
        q[tail++] = i;
    }

    int lo = n - m + 1;
    if (lo < 1) lo = 1;
    long long ans = dp[lo];
    for (int j = lo + 1; j <= n; j++) ans = std::min(ans, dp[j]);
    printf("%lld\n", ans);
    return 0;
}
