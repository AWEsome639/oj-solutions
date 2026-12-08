// LOJ 10177 「一本通 5.5 例 3」修剪草坪
// 补集转化：总效率 - 最少「放弃」代价。设 dp[i] 为第 i 只牛不选、前 i 只满足约束的最小放弃和。
// 不能连续选超过 K 只 ⇒ 相邻两次不选的距离 ≤ K+1，故
//   dp[i] = E_i + min(dp[j])，j ∈ [i-K-1, i-1]（0 号虚拟不选点，dp[0]=0）。
// 窗口最小值用单调队列；结尾要求 N-j ≤ K，答案 = total - min(dp[j])，j ∈ [N-K, N]。
#include <cstdio>
#include <algorithm>

static int N, K;
static long long E[100005], dp[100005];
static int q[100005];

int main() {
    if (scanf("%d %d", &N, &K) != 2) return 0;
    long long total = 0;
    for (int i = 1; i <= N; i++) {
        scanf("%lld", &E[i]);
        total += E[i];
    }

    int head = 0, tail = 0;
    dp[0] = 0;
    q[tail++] = 0;
    for (int i = 1; i <= N; i++) {
        while (head < tail && q[head] < i - K - 1) head++;
        dp[i] = dp[q[head]] + E[i];
        while (head < tail && dp[q[tail - 1]] >= dp[i]) tail--;
        q[tail++] = i;
    }

    int lo = N - K;
    if (lo < 0) lo = 0;
    long long best = dp[lo];
    for (int j = lo + 1; j <= N; j++) best = std::min(best, dp[j]);
    printf("%lld\n", total - best);
    return 0;
}
