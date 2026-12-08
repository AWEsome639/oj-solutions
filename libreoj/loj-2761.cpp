// LOJ 2761 「JOI 2013 Final」彩灯 (電飾)
// 至多把一段连续彩灯取反一次, 求最长"交替列"长度.
// 记 d[i] = (a[i] == a[i+1]) (i=1..N-1): 1 表示这里是"断点"(破坏交替).
// 取反 [p,q] 时: 段内相邻比较全部同时取反 -> 断点性质不变;
//               只有两个边界 d[p-1], d[q] 被取反.
// 于是问题化为: 在 d 中至多把一个或两个位置 1->0, 使最长连续 0 段最长.
// 任意一对 b1<b2 都可通过 p=b1+1,q=b2 做到(单个则为 p=1 或 q=N).
// 只需枚举: 不翻 / 翻一个 1 / 翻相邻两个 1(中间全 0, 即 1 位置序列中相邻两项).
// 答案(灯数) = 最长 0 段长度 + 1.  O(N)
#include <cstdio>
#include <vector>
#include <algorithm>

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    std::vector<int> a(n + 1), d(n + 1), zl(n + 1, 0), zr(n + 2, 0);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    if (n == 1) { printf("1\n"); return 0; }
    int m = n - 1;                       // d[1..m]
    for (int i = 1; i <= m; ++i) d[i] = (a[i] == a[i + 1]) ? 1 : 0;

    int bestZero = 0;                    // 不操作时最长 0 段
    for (int i = 1; i <= m; ++i) {
        if (d[i] == 0) zl[i] = zl[i - 1] + 1;
        else zl[i] = 0;
        bestZero = std::max(bestZero, zl[i]);
    }
    for (int i = m; i >= 1; --i) {
        if (d[i] == 0) zr[i] = zr[i + 1] + 1;
        else zr[i] = 0;
    }
    int ans = bestZero + 1;              // 灯数 = 0 段长 + 1

    std::vector<int> ones;               // d 中所有 1 的位置
    for (int i = 1; i <= m; ++i) if (d[i]) ones.push_back(i);

    // 翻单个 1
    for (int idx = 0; idx < (int)ones.size(); ++idx) {
        int i = ones[idx];
        int left = (i >= 2) ? zl[i - 1] : 0;
        int right = (i + 1 <= m) ? zr[i + 1] : 0;
        ans = std::max(ans, left + right + 2);          // (left+1+right)+1
        // 翻相邻两个 1 (中间必须全 0, 即 ones 里相邻两项)
        if (idx + 1 < (int)ones.size()) {
            int j = ones[idx + 1];
            int l2 = (i >= 2) ? zl[i - 1] : 0;
            int r2 = (j + 1 <= m) ? zr[j + 1] : 0;
            ans = std::max(ans, l2 + (j - i) + r2 + 2);
        }
    }
    printf("%d\n", ans);
    return 0;
}
