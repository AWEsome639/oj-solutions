// UOJ #177 新年的腮雷  (standard IO, must have main)
// 二分答案 + 倒序拆分贪心
// 正解思路：二分最终威力 X；把合并过程倒过来看成"拆分"：一个数 x 拆成 x-b_1, ..., x-b_m。
// 判定 X 是否可行：维护可拆分数集 S（初始 {X}）与尚未匹配的 a 集 T（从大到小用）。
//   |S| == |T| 时：排序后逐项检查 S_i >= T_i。
//   |S| <  |T| 时：取 x = max S, y = max T（单调下降）。
//      * x < y                -> 无解
//      * x - min(b) >= y      -> 拆掉 max S 不劣（拆出来的最大值仍 >= y）
//      * 否则                  -> y 不可能由任何拆分产生，必须用 S 中现成的元素
//                                与 y 对应：取 S 中 >= y 的最小者匹配掉。
// 复杂度 O(n log n log V)。
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <set>

static const int MAXN = 50005;

static int n, m;
static long long a[MAXN];
static long long b[MAXN];

static bool feasible(long long X)
{
    std::multiset<long long> S;
    S.insert(X);
    int j = n - 1; // 尚未匹配的最大 a 的下标（a 升序）
    for (;;) {
        if (j < 0) return S.empty();
        if (S.empty()) return false;
        if ((int)S.size() == j + 1) {
            // 数量刚好，排序后逐项比较
            std::multiset<long long>::iterator it = S.begin();
            for (int i = 0; i <= j; ++i, ++it)
                if (*it < a[i]) return false;
            return true;
        }
        // 此时 |S| < |T|
        long long x = *S.rbegin(); // max S
        long long y = a[j];        // max T
        if (x < y) return false;
        if (x - b[0] >= y) {
            // 拆最大值
            S.erase(--S.end());
            for (int t = 0; t < m; ++t) S.insert(x - b[t]);
        } else {
            // 不能拆：把 max T 与 S 中最小的 >= y 元素配掉
            std::multiset<long long>::iterator it = S.lower_bound(y);
            if (it == S.end()) return false;
            S.erase(it);
            --j;
        }
    }
}

int main()
{
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; ++i) {
        if (scanf("%lld", &a[i]) != 1) return 0;
    }
    for (int i = 0; i < m; ++i) {
        if (scanf("%lld", &b[i]) != 1) return 0;
    }
    std::sort(a, a + n);
    std::sort(b, b + m);

    // 下界：最终值 >= max a（每个叶子的值 = a_i + 路径 b 和 >= a_i）
    long long lo = a[n - 1];
    // 上界：取"完全 m 叉树"（所有叶子深度 <= d，d 为最小使 m^d >= n 的深度），
    // 其代价 <= max(a) + d * max(b)，因此一定可行。
    long long d = 0, cap = 1;
    while (cap < n) {
        cap *= m;
        ++d;
    }
    long long hi = a[n - 1] + d * b[m - 1];
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (feasible(mid)) hi = mid;
        else lo = mid + 1;
    }
    printf("%lld\n", lo);
    return 0;
}
