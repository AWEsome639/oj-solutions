// P1897 电梯里的尴尬
// 电梯必到「最高楼层」一次（上去要经过所有更低层，顺路停靠）
// 总时间 = 上行 max*6 + 下行 max*4 + 每个「有人下的楼层」开门 5 + 每人下电梯 1
#include <cstdio>
#include <algorithm>
using namespace std;
static int a[100005];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) { printf("0\n"); return 0; }
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
    sort(a, a + n);
    long long mx = a[n - 1];
    long long distinct = 1;
    for (int i = 1; i < n; ++i) if (a[i] != a[i - 1]) ++distinct;
    long long ans = mx * 6 + mx * 4 + distinct * 5 + n;
    printf("%lld\n", ans);
    return 0;
}
