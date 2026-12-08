// UOJ #229 【IOI2015】Boxes
// 函数式题：只实现 delivery()，不使用 main()，由 grader.cpp 提供 IO。
//
// 模型：
//   所有「从 0 出发、最终回 0」的行程只有两种形态：
//     ① 单方向往返，最远到 d，耗时 2d，最多带 K 个；
//     ② 绕整圈，耗时 L，最多带 K 个。
//   引理 1：最优解至多用 1 个整圈。
//     若用 2 个整圈（共 2L），把它们服务的队伍按「位置距 0 的短侧」分成上半 / 下半两侧，
//     每侧至多 2K 个，故可用至多 2 趟往返覆盖，代价 ≤ 2·(L/2) + 2·(L/2) = 2L，不劣。
//   引理 2：存在最优解形如「前缀走顺时针往返、中间至多 K 个由整圈带走、后缀走逆时针往返」。
//     交换论证：若顺时针组里有位置比圈组更远的队伍，互换两人代价不增（代价对每个位置单调）；
//     逆时针组同理。
//   于是：
//     A[i] = 用顺时针往返服务 p[0..i-1] 的最小代价 = 2*p[i-1] + A[i-K]
//     B[i] = 用逆时针往返服务 p[i..N-1] 的最小代价 = 2*(L-p[i]) + B[min(i+K,N)]
//     ans  = min( min_i A[i]+B[i] , min_i A[i] + L + B[min(i+K,N)] )
//   复杂度 O(N)。

#include "boxes.h"
#include <cstdlib>
#include <algorithm>

long long delivery(int N, int K, int L, int positions[]) {
    // ---- 防御：题目保证 1<=K<=N，1<=L，positions 非降且落在 [0,L-1] ----
    // 合法数据永不触发；越界即 abort（不静默继续）。
    if (N <= 0) return 0;
    if (K < 1 || L < 1) abort();
    for (int i = 0; i < N; ++i) {
        int x = positions[i];
        if (x < 0 || x >= L) abort();
        if (i > 0 && positions[i - 1] > x) abort();
    }

    const long long INF = (long long)8e18;

    // A 用长度 N+1 的数组；B 同理。N=1e7 时约 160MB，远低于 1500MB。
    long long *A = (long long *)malloc(((size_t)N + 1) * sizeof(long long));
    long long *B = (long long *)malloc(((size_t)N + 1) * sizeof(long long));
    if (!A || !B) abort();

    A[0] = 0;
    for (int i = 1; i <= N; ++i) {
        // 最远的一趟到 p[i-1]，同趟顺带带走它前面最多 K-1 个
        long long prev = (i - K >= 0) ? A[i - K] : 0;
        A[i] = 2LL * (long long)positions[i - 1] + prev;
    }

    B[N] = 0;
    for (int i = N - 1; i >= 0; --i) {
        // 逆时针方向：p[i] 是这组里最远的，距离 L-p[i]
        int nxt = i + K;
        if (nxt > N) nxt = N;
        B[i] = 2LL * ((long long)L - (long long)positions[i]) + B[nxt];
    }

    long long ans = INF;
    for (int i = 0; i <= N; ++i) {
        long long v = A[i] + B[i];                    // 不用整圈
        if (v < ans) ans = v;
        int j = i + K;                                // 整圈带走 p[i..j-1]
        if (j > N) j = N;
        v = A[i] + (long long)L + B[j];
        if (v < ans) ans = v;
    }

    free(A);
    free(B);
    return ans;
}
