// UOJ #110 【APIO2015】Bali Sculptures
// 标准 IO（附件只有 ex_sculpture1.in/.out，无 xxx.h + grader.cpp）
// 逐位贪心 + 可行性 DP：从高位到低位决定答案的每一位。
//   mask = 已确定的高位 | (低位全 1)，问是否存在 A<=k<=B 的分组使每组和 s 满足 (s|mask)==mask。
//   A==1  -> dp[i] = 前 i 个的最少组数，判 dp[N]<=B。
//   A>1   -> 约束保证 N<=100，dp[i][j] = 前 i 个切成 j 组是否可行。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

static int N, A, B;
static long long y[2005];
static long long pref[2005];

static bool feasible(long long mask) {
    if (A == 1) {
        // 最少组数 DP
        static int dp[2005];
        const int INF = 0x3f3f3f3f;
        dp[0] = 0;
        for (int i = 1; i <= N; ++i) dp[i] = INF;
        for (int i = 1; i <= N; ++i) {
            const long long pi = pref[i];
            for (int k = 0; k < i; ++k) {
                if (dp[k] >= INF) continue;
                long long s = pi - pref[k];
                if ((s | mask) == mask && dp[k] + 1 < dp[i]) dp[i] = dp[k] + 1;
            }
        }
        return dp[N] <= B;
    }
    // dp[i][j]：前 i 个切成 j 组
    const int cap = std::min(B, N);
    const size_t row = (size_t)cap + 1;
    unsigned char *dp = (unsigned char *)calloc((size_t)(N + 1) * row, 1);
    if (!dp) return false;
    dp[0] = 1;
    for (int i = 1; i <= N; ++i) {
        const long long pi = pref[i];
        const int jmax = std::min(cap, i);
        for (int j = 1; j <= jmax; ++j) {
            unsigned char *cur = dp + (size_t)i * row;
            for (int k = j - 1; k < i; ++k) {
                if (!dp[(size_t)k * row + (j - 1)]) continue;
                long long s = pi - pref[k];
                if ((s | mask) == mask) { cur[j] = 1; break; }
            }
        }
    }
    bool ok = false;
    const unsigned char *last = dp + (size_t)N * row;
    for (int j = A; j <= cap; ++j)
        if (last[j]) { ok = true; break; }
    free(dp);
    return ok;
}

int main() {
    if (scanf("%d %d %d", &N, &A, &B) != 3) return 0;
    if (N < 1) return 0;
    for (int i = 1; i <= N; ++i)
        if (scanf("%lld", &y[i]) != 1) return 0;
    pref[0] = 0;
    for (int i = 1; i <= N; ++i) pref[i] = pref[i - 1] + y[i];

    // 总和 <= 2000*1e9 = 2e12 < 2^41，从 45 位起扫足够
    long long ans = 0;
    for (int b = 45; b >= 0; --b) {
        long long mask = ans | ((1LL << b) - 1);
        if (!feasible(mask)) ans |= (1LL << b);
    }
    printf("%lld\n", ans);
    return 0;
}
