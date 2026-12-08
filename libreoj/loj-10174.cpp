// LOJ #10174 「一本通 5.4 练习 3」动物园
// 原题：APIO 2007 Zoo
// 算法：枚举前 5 个围栏的状态（2^5 = 32 种），把环展开成链做状压 DP，
//       状态为最近 5 个围栏的移走情况；窗口 E..E+4 在到达位置 E+4 时结算。
//       展开时把位置 N+1..N+4 强制为位置 1..4，从而环首尾自洽。
// 复杂度：O(32 * N * 32 * 2)。
// C++14

#include <cstdio>
#include <algorithm>

static const int K = 5;              // 每个小朋友可见的连续围栏数
static const int S = 1 << K;         // 状态数 32
static const int MAXN = 10000 + 5;
static const int NEG = -1000000000;

int n, c;
static int cnt[MAXN][S];
static int dp[S], ndp[S];

int main() {
    if (std::scanf("%d %d", &n, &c) != 2) return 0;

    for (int e = 1; e <= n; ++e)
        for (int m = 0; m < S; ++m) cnt[e][m] = 0;

    for (int i = 0; i < c; ++i) {
        int e, f, l;
        if (std::scanf("%d %d %d", &e, &f, &l) != 3) return 0;

        int fear = 0, like = 0;
        for (int j = 0; j < f; ++j) {
            int p;
            std::scanf("%d", &p);
            int d = ((p - e) % n + n) % n;          // 0..4
            fear |= 1 << (K - 1 - d);
        }
        for (int j = 0; j < l; ++j) {
            int p;
            std::scanf("%d", &p);
            int d = ((p - e) % n + n) % n;          // 0..4
            like |= 1 << (K - 1 - d);
        }

        for (int m = 0; m < S; ++m) {
            bool happy = false;
            if (fear != 0 && (m & fear) != 0) happy = true;             // 有害怕的被移走
            if (!happy && like != 0 && ((~m) & like) != 0) happy = true; // 有喜欢的没被移走
            if (happy) ++cnt[e][m];
        }
    }

    int best = 0;
    for (int init = 0; init < S; ++init) {
        for (int m = 0; m < S; ++m) dp[m] = NEG;

        // 位置 1..5 由 init 给定，bit k = 位置 5-k；小朋友 E=1 的窗口正好是 1..5。
        dp[init] = cnt[1][init];

        for (int i = K + 1; i <= n + K - 1; ++i) {   // i = 6 .. n+4
            for (int m = 0; m < S; ++m) ndp[m] = NEG;
            int e = i - (K - 1);                     // 窗口 e..e+4 恰为 i-4..i

            for (int m = 0; m < S; ++m) {
                if (dp[m] == NEG) continue;
                for (int b = 0; b < 2; ++b) {
                    if (i > n) {                     // 环回绕：位置 i-n 已被 init 固定
                        int p = i - n;               // 1..4
                        int need = (init >> (K - p)) & 1;
                        if (b != need) continue;
                    }
                    int nm = ((m << 1) | b) & (S - 1);
                    int val = dp[m] + cnt[e][nm];
                    if (val > ndp[nm]) ndp[nm] = val;
                }
            }
            for (int m = 0; m < S; ++m) dp[m] = ndp[m];
        }

        for (int m = 0; m < S; ++m) best = std::max(best, dp[m]);
    }

    std::printf("%d\n", best);
    return 0;
}
