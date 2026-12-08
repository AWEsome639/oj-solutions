// UOJ #1008 【CSP-S 2025】社团招新
// 最优化：n 为偶数，每人分到 3 个部门之一，每个部门人数 <= n/2。
// 记 m = n/2。先取每人单独最优（不计人数限制）的分配 B。
// 至多一个部门超标。若部门 p 有 c_p = m + k > m 人，
// 则任何可行解至少要移走 k 个 B 中在 p 的人（因为剩下两个部门各至多 m 人，
// 而 c_q + c_r = m - k，故空闲位 free_q = m - c_q = k + c_r >= k，free_r 同理），
// 且把一个人 i 移出 p 的损失为 a[i][p] - a[i][j] >= a[i][p] - max(a[i][q], a[i][r])。
// 由于 free_q, free_r 都 >= k，任何拆法都装得下，故互不耦合；
// 取 k 个 "最优替代损失" 最小的即可。
#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        int m = n / 2;
        int cnt[3] = {0, 0, 0};
        vector<int> best_cost[3];
        long long total = 0;
        for (int i = 0; i < n; ++i) {
            int a[3];
            if (scanf("%d %d %d", &a[0], &a[1], &a[2]) != 3) return 0;
            int b = 0;
            if (a[1] > a[b]) b = 1;
            if (a[2] > a[b]) b = 2;
            total += a[b];
            ++cnt[b];
            int alt = 0;                       // a[*] >= 0
            for (int j = 0; j < 3; ++j)
                if (j != b && a[j] > alt) alt = a[j];
            best_cost[b].push_back(a[b] - alt);
        }
        int p = -1;
        for (int j = 0; j < 3; ++j)
            if (cnt[j] > m) p = j;
        if (p >= 0) {
            int k = cnt[p] - m;
            vector<int> &v = best_cost[p];
            sort(v.begin(), v.end());
            for (int i = 0; i < k; ++i) total -= v[i];
        }
        printf("%lld\n", total);
    }
    return 0;
}
