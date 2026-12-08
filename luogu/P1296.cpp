// P1296 奶牛的耳语：排序后双指针，数满足 |p_i - p_j| <= d 的无序对
#include <cstdio>
#include <algorithm>
using namespace std;
static int p[1000005];
int main() {
    int n, d;
    if (scanf("%d %d", &n, &d) != 2) return 0;
    for (int i = 0; i < n; ++i) scanf("%d", &p[i]);
    sort(p, p + n);
    long long ans = 0;
    int j = 0;
    for (int i = 0; i < n; ++i) {
        if (j < i) j = i;
        while (j + 1 < n && p[j + 1] - p[i] <= d) ++j;
        if (j > i) ans += j - i;
    }
    printf("%lld\n", ans);
    return 0;
}
