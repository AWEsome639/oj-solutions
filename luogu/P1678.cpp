// P1678 烦恼的高考志愿：每名学生找分数线最接近的学校，求 |差| 之和
// 学校排序后对每个估分二分，检查相邻两个候选
#include <cstdio>
#include <algorithm>
#include <cstdlib>
using namespace std;
static long long a[100005];
int main() {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 0;
    for (int i = 0; i < m; ++i) scanf("%lld", &a[i]);
    sort(a, a + m);
    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        long long b; scanf("%lld", &b);
        int p = (int)(lower_bound(a, a + m, b) - a);
        long long best = -1;
        if (p < m) best = llabs(a[p] - b);
        if (p > 0) { long long d = llabs(a[p-1] - b); if (best < 0 || d < best) best = d; }
        ans += best;
    }
    printf("%lld\n", ans);
    return 0;
}
