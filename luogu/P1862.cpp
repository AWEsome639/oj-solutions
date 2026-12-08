// P1862 输油管道问题：主管道东西向 ⇒ 只与 y 有关
// 让 Σ|y_i − y0| 最小 ⇒ y0 取 y 的中位数
#include <cstdio>
#include <algorithm>
using namespace std;
static int y[10005];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) { int x; scanf("%d %d", &x, &y[i]); }
    sort(y, y + n);
    int med = y[n / 2];
    long long ans = 0;
    for (int i = 0; i < n; ++i) ans += (y[i] > med) ? (y[i] - med) : (med - y[i]);
    printf("%lld\n", ans);
    return 0;
}
