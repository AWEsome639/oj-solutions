// UOJ #623 【统一省选2021 B卷】数对
// 计数：有序对 (i,j), i != j, 且 a_i | a_j
// 做法：值域桶 + 枚举倍数。令 cnt[v] = 值为 v 的个数，S(v) = sum_{k>=1} cnt[k*v]，
//       ans = sum_{v} cnt[v]*S(v) - n   （减去 n 个 i==j 的自配对）
// 复杂度 O(M log M)，M = max a_i <= 5e5；答案上界 n*(n-1) ~ 4e10，开 long long。
#include <cstdio>
#include <vector>

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    std::vector<int> a(n);
    int maxv = 0;
    for (int i = 0; i < n; ++i) {
        scanf("%d", &a[i]);
        if (a[i] > maxv) maxv = a[i];
    }

    std::vector<int> cnt(maxv + 1, 0);
    for (int i = 0; i < n; ++i) ++cnt[a[i]];

    long long ans = 0;
    for (int v = 1; v <= maxv; ++v) {
        if (cnt[v] == 0) continue;          // 只对出现过的值筛倍数
        long long s = 0;
        for (int m = v; m <= maxv; m += v) s += cnt[m];
        ans += (long long)cnt[v] * s;
    }
    ans -= n;                                // 去掉 i == j（a_i | a_i 恒成立）

    printf("%lld\n", ans);
    return 0;
}
