// LibreOJ #10021  「一本通 1.3 例 4」Addition Chains   (经典题 / UVa 529 同源)
//
// 题意：加法链 a[0]=1 < a[1] < ... < a[m]=n，且每个 a[k] (1<=k<=m) 都满足
//       a[k] = a[i] + a[j] (0 <= i,j <= k-1，i、j 可相等)。求 m 最小的一条，
//       “可能存在多个数列，只输出任意一个满足条件的就可以”（原题 SPJ 口径）。
//
// 做法：迭代加深 DFS（IDDFS）。从短的深度上限往长试，第一个搜到的解就是最短的。
//   剪枝 1（可行性）：当前最大元 a[d] 每步最好情况是翻倍，
//                     若 a[d] * 2^(limit-d) < n 则这一支必死。
//   剪枝 2（优化搜索顺序）：每一层的下一项按【从大到小】枚举，
//                     这样先撞上解，且这条 tie-break 与官方样例逐行一致。
//   剪枝 3：下一项必须严格大于 a[d] 且不超过 n；重复和去重。
//   剪枝 4（候选下界）：候选 s 若 s * 2^(剩余步数) < n，则从 s 之后怎么走都
//                     追不上 n，直接丢掉。这条只砍死分支，不影响首个解。
//
// C++14，禁用 bits/stdc++.h。
#include <cstdio>
#include <algorithm>

namespace {

const int MAXD = 64;          // 链长上限（n<=100 时实际不超过 11，留足余量）

int n;                        // 当前测试点的目标值
int a[MAXD];                  // 当前部分链，a[0] = 1

// 从当前值 v 出发，还允许走 steps 步，最理想（每步都翻倍）能否够到 n。
// 用 long long 计算，避免 1 << 31 以上的移位 UB。
bool canReach(int v, int steps) {
    if (steps >= 31) return true;                 // 2^31 已大于任何合法 n
    long long cap = static_cast<long long>(v) << steps;
    return cap >= n;
}

// a[0..d] 已填好，a[d] 是当前最大元；本轮深度上限为 limit（最后一个下标）。
bool dfs(int d, int limit) {
    if (d == limit) return a[d] == n;
    if (!canReach(a[d], limit - d)) return false;

    // 收集所有合法的“下一项”，然后按从大到小依次尝试。
    int cand[MAXD * MAXD];
    int cnt = 0;
    for (int i = d; i >= 0; --i) {
        for (int j = i; j >= 0; --j) {
            int s = a[i] + a[j];
            if (s <= a[d] || s > n) continue;     // 必须严格递增，且不能超过 n
            if (!canReach(s, limit - d - 1)) continue;  // 取它之后已追不上 n
            cand[cnt++] = s;
        }
    }
    std::sort(cand, cand + cnt, [](int x, int y) { return x > y; });

    for (int k = 0; k < cnt; ++k) {
        if (k > 0 && cand[k] == cand[k - 1]) continue;   // 去重
        a[d + 1] = cand[k];
        if (dfs(d + 1, limit)) return true;
    }
    return false;
}

// 求出 n 的最短加法链，结果留在 a[0..len-1]，返回链长 len。
int solve(int target, int out[]) {
    if (target <= 1) {                    // n = 1：链就是单个 1
        out[0] = 1;
        return 1;
    }
    n = target;
    for (int limit = 1; limit < MAXD - 1; ++limit) {   // 深度上限逐层加深
        a[0] = 1;
        if (dfs(0, limit)) {
            int len = limit + 1;
            for (int i = 0; i < len; ++i) out[i] = a[i];
            return len;
        }
    }
    out[0] = 1;                           // 理论上到不了这里
    return 1;
}

}  // namespace

int main() {
    int res[MAXD];
    int x;
    while (std::scanf("%d", &x) == 1 && x != 0) {
        int len = solve(x, res);
        for (int i = 0; i < len; ++i) {
            if (i) std::printf(" ");
            std::printf("%d", res[i]);
        }
        std::printf("\n");
    }
    return 0;
}
