// UOJ #422 【集训队作业2018】小Z的礼物
//
// 每次投入硬币，等概率返回一条相邻格子对（四连通边）。喜欢(* )的格子只要作为
// 某条被抽到的边端点出现过一次就算“获得”。求集齐全部 * 的期望次数。
//
// 把格子看成点、相邻关系看成边：E 条边，每次等概率抽一条；A_v = 事件“点 v 始终
// 没被抽到的边覆盖”。由容斥 + 期望的尾和：
//   E[T] = sum_{t>=0} P(T>t)
//        = sum_{S!=空} (-1)^{|S|+1} / q_S ,  q_S = (#与 S 相邻的边)/E
// 而 #与 S 相邻的边 = E - e(V\S)（两端都不在 S 内的边的条数），于是
//   ans = -E * sum_{k<E} G[k] * inv(E-k),
//   G[k] = sum_{W ⊇ 非*格子, e(W)=k} (-1)^{cnt-|W∩*|},  W = V\S.
// 只要算出 e(W) 的分布 G[k] 即可。n<=6，按列、列内按行做插头 DP，
// 轮廓线 n 位（第 i 位 = 该行“当前列”是否在 W 内），代价 e(W) 作为 DP 维度。

#include <cstdio>
#include <vector>
#include <algorithm>

static const int MOD = 998244353;

static inline void addmod(int &a, int b) { a += b; if (a >= MOD) a -= MOD; }
static inline void submod(int &a, int b) { a -= b; if (a < 0) a += MOD; }

int main() {
    int n = 0, m = 0;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    static char grid[8][128];
    for (int i = 0; i < n; ++i) {
        if (scanf("%127s", grid[i]) != 1) return 0;
    }

    // 边的总数
    long long E = 1LL * n * (m - 1) + 1LL * (n - 1) * m;

    int nMasks = 1 << n;
    int W = (int)E + 4;  // 多留 2 格，避免 k+2 边界越界
    std::vector<int> dp((size_t)nMasks * W, 0), ndp((size_t)nMasks * W, 0);
    dp[0] = 1;
    int hi = 0;  // 当前可达的 e(W) 上界

    for (int j = 0; j < m; ++j) {
        for (int i = 0; i < n; ++i) {
            const bool star = (grid[i][j] == '*');
            const int bit = 1 << i;
            const int upBit = (i > 0) ? (1 << (i - 1)) : 0;
            std::fill(ndp.begin(), ndp.end(), 0);
            for (int mask = 0; mask < nMasks; ++mask) {
                const int *src = &dp[(size_t)mask * W];
                const int bOld = (mask >> i) & 1;       // 左邻格 (i, j-1) 是否在 W
                const int bUp = upBit && (mask & upBit); // 上邻格 (i-1, j) 是否在 W
                const int inMask = mask | bit;
                const int outMask = mask & ~bit;
                int *dstIn = &ndp[(size_t)inMask * W];
                int *dstOut = &ndp[(size_t)outMask * W];
                if (bOld && bUp) {
                    for (int k = 0; k <= hi; ++k) {
                        int v = src[k];
                        if (!v) continue;
                        addmod(dstIn[k + 2], v);
                        if (star) submod(dstOut[k], v);
                    }
                } else if (bOld || bUp) {
                    for (int k = 0; k <= hi; ++k) {
                        int v = src[k];
                        if (!v) continue;
                        addmod(dstIn[k + 1], v);
                        if (star) submod(dstOut[k], v);
                    }
                } else {
                    for (int k = 0; k <= hi; ++k) {
                        int v = src[k];
                        if (!v) continue;
                        addmod(dstIn[k], v);
                        if (star) submod(dstOut[k], v);
                    }
                }
            }
            dp.swap(ndp);
            hi += 2;
            if (hi > (int)E) hi = (int)E;
        }
    }

    // G[k] = 所有 W 的权值之和
    std::vector<long long> G((size_t)E + 1, 0);
    for (int mask = 0; mask < nMasks; ++mask) {
        const int *src = &dp[(size_t)mask * W];
        for (int k = 0; k <= (int)E; ++k) G[(size_t)k] += src[k];
    }

    // 逆元表 1..E
    std::vector<long long> inv((size_t)E + 1, 0);
    if (E >= 1) {
        inv[1] = 1;
        for (int i = 2; i <= (int)E; ++i)
            inv[i] = (MOD - (MOD / i) * inv[MOD % i] % MOD) % MOD;
    }

    // ans = -E * sum_{k=0}^{E-1} G[k] / (E-k)   （k=E 对应 S=空，容斥里不含）
    long long S = 0;
    for (int k = 0; k < (int)E; ++k) {
        long long g = G[(size_t)k] % MOD;
        if (g < 0) g += MOD;
        S = (S + g % MOD * inv[(size_t)((int)E - k)]) % MOD;
    }
    long long ans = (MOD - E % MOD) % MOD * S % MOD;
    ans %= MOD;
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
