// P1652 圆：圆两两不交 ⇒ 一条曲线最少穿过的边界数 = 「恰有一个端点在圆内」的圆个数
#include <cstdio>
static long long cx[55], cy[55], r[55];
static bool inCircle(long long x, long long y, int i) {
    long long dx = x - cx[i], dy = y - cy[i];
    return dx * dx + dy * dy < r[i] * r[i];
}
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) scanf("%lld", &cx[i]);
    for (int i = 0; i < n; ++i) scanf("%lld", &cy[i]);
    for (int i = 0; i < n; ++i) scanf("%lld", &r[i]);
    long long x1, y1, x2, y2;
    scanf("%lld %lld %lld %lld", &x1, &y1, &x2, &y2);
    int ans = 0;
    for (int i = 0; i < n; ++i)
        if (inCircle(x1, y1, i) != inCircle(x2, y2, i)) ++ans;
    printf("%d\n", ans);
    return 0;
}
