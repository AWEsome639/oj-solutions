// P1824 进击的奶牛：最大化「最近两头牛的距离」
// 排序后二分答案 d，贪心验证：能放下 m 头牛即可行
#include <cstdio>
#include <algorithm>
using namespace std;
static long long x[100005];
int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; ++i) scanf("%lld", &x[i]);
    sort(x, x + n);
    long long lo = 0, hi = x[n - 1] - x[0], ans = 0;
    while (lo <= hi) {
        long long mid = (lo + hi) >> 1;
        int cnt = 1; long long last = x[0];
        for (int i = 1; i < n; ++i)
            if (x[i] - last >= mid) { ++cnt; last = x[i]; }
        if (cnt >= m) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    printf("%lld\n", ans);
    return 0;
}
