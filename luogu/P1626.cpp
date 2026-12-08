// P1626 象棋比赛：N 人等级互不相同，办 K 场，每人最多当一次黑棋、一次白棋。
// 排序后，「相邻两人对弈」恰好对应「某人当一次黑 + 某人当一次白」，
// 且路径图上每个点最多左右各一条 ⇒ 任意选边都合法。
// ⇒ 答案 = K 个最小的相邻差之和。
#include <cstdio>
#include <algorithm>
using namespace std;
static long long a[100005], d[100005];
int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    sort(a, a + n);
    for (int i = 0; i + 1 < n; ++i) d[i] = a[i+1] - a[i];
    sort(d, d + n - 1);
    long long ans = 0;
    for (int i = 0; i < k; ++i) ans += d[i];
    printf("%lld\n", ans);
    return 0;
}
