// loj-3092 「BJOI2019」排兵布阵
// 题意：s 个对手、n 座城堡，每名玩家 m 名士兵。小 C 对每座城堡派 a_i 人，
//       Σa_i <= m。对第 i 座城堡，若 a_i > 2·b_{k,i}（对手 k 的派兵），得 i 分。
//       对 s 个对手的分数累加，求最大总分。s,n <= 100，m <= 20000。
// 做法：城堡之间独立，对第 i 座城堡把 s 个 b 排序，打败"恰 t 个"所需最少士兵
//       是 2·(第 t 小的 b)+1，得分 t·i。于是变成分组背包（每座城堡选一个档位）。
//       dp[j] = 花不超过 j 人时的最大得分；按城堡逐个转移，转移用旧 dp。
//       复杂度 O(n·s·m) 最坏 2e8，实测在 1s 内。
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int s, n, m;
    if (scanf("%d %d %d", &s, &n, &m) != 3) return 0;
    vector<vector<int>> b(s, vector<int>(n));
    for (int k = 0; k < s; k++)
        for (int i = 0; i < n; i++) scanf("%d", &b[k][i]);

    vector<int> dp(m + 1, 0), ndp(m + 1, 0);
    vector<int> vals(s);
    for (int i = 1; i <= n; i++) {
        for (int k = 0; k < s; k++) vals[k] = b[k][i - 1];
        sort(vals.begin(), vals.end());
        // 档位：打 t 个对手，花费 2*vals[t-1]+1。同值只保留最大的 t。
        vector<pair<int, int>> opt;
        for (int j = s - 1; j >= 0; j--) {
            if (j + 1 < s && vals[j] == vals[j + 1]) continue;
            int cost = 2 * vals[j] + 1;
            if (cost > m) continue;
            opt.push_back({cost, (j + 1) * i});
        }
        if (opt.empty()) continue;
        ndp = dp;  // 该城堡一人不派
        for (const auto &o : opt) {
            int cost = o.first, val = o.second;
            for (int j = cost; j <= m; j++) {
                int cand = dp[j - cost] + val;
                if (cand > ndp[j]) ndp[j] = cand;
            }
        }
        dp.swap(ndp);
    }
    printf("%d\n", dp[m]);
    return 0;
}
