// UOJ #916 【CSP-S 2024】染色
// 标准 I/O，非交互、非 SPJ；输出每组数据最大得分。
//
// 记 dp[i][j]：前缀 1..i 已染色，位置 i 是「当前色」的最后一个，位置 j 是「另一色」
// 的最后一个（j = 0 表示另一色还没有元素）。得分只看「左侧最近的同色数」，
// 而它由 i、j 两个最后位置完全决定，所以状态足够。
//   dp[i+1][j]   = dp[i][j] + [A_i == A_{i+1}] * A_{i+1}          （同色接续）
//   dp[i+1][i]   = max_j { dp[i][j] + [A_j == A_{i+1}] * A_{i+1} }（换到另一色）
// 两种转移都要求 j 是「另一色的最后位置」，故 j < i 恒成立。
//
// 优化：同色接续对**所有**状态加同一个增量 d，于是存 g[i][j] = dp[i][j] - S_i
// （S_i 为增量前缀和），接续转移变成 g 不变；换色转移只需
//   max( 全局 max g , M[A_{i+1}] + A_{i+1} ) - d，其中 M[v] = max_{A_j = v} g[·][j]。
// M[v]、全局 max 在新建状态时增量更新（g 永不变小），故 O(n)。

#include <cstdio>
#include <vector>
#include <algorithm>

typedef long long ll;

const int MAXA = 1000000;  // A_i <= 1e6

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;

    std::vector<ll> M(MAXA + 2, 0);    // M[v] = max g over 已知状态 j 且 A_j == v
    std::vector<char> used(MAXA + 2, 0);
    std::vector<int> touched;          // 每组数据后只清用到的值，避免 O(T * 1e6) memset
    std::vector<int> A;

    while (T-- > 0) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        A.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            if (scanf("%d", &A[i]) != 1) return 0;
        }

        touched.clear();
        ll S = 0;            // 增量前缀和
        ll globalMax = 0;    // 当前所有状态的 max g，含 j = 0（空另一色，g = 0）
        for (int i = 1; i <= n - 1; ++i) {
            ll d = (A[i] == A[i + 1]) ? (ll)A[i + 1] : 0LL;
            int v = A[i + 1];
            ll best = globalMax;
            if (used[v]) best = std::max(best, M[v] + (ll)v);
            ll newRaw = best - d;
            S += d;

            // 新建状态 j = i，其值为 newRaw，对应数值 A[i]
            int u = A[i];
            if (!used[u]) {
                used[u] = 1;
                M[u] = newRaw;
                touched.push_back(u);
            } else if (newRaw > M[u]) {
                M[u] = newRaw;
            }
            if (newRaw > globalMax) globalMax = newRaw;
        }

        printf("%lld\n", S + globalMax);

        for (size_t k = 0; k < touched.size(); ++k) used[touched[k]] = 0;
    }
    return 0;
}
