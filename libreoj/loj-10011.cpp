// loj-10011 「一本通 1.2 例 1」愤怒的牛
// 题意：n 个牛舍位置 x_i，放 m 头牛，使任意两头牛的最小距离尽量大。
// 做法：二分答案 d —— 判断能否放下 m 头牛且相邻间距 >= d（贪心放）。
//       n <= 1e5，x_i <= 1e9。复杂度 O(n log 1e9)。
#include <cstdio>
#include <algorithm>
using namespace std;

static int n, m;
static int x[100005];

bool check(int d) {
    int cnt = 1;
    int last = x[0];
    for (int i = 1; i < n; i++) {
        if (x[i] - last >= d) {
            cnt++;
            last = x[i];
            if (cnt >= m) return true;
        }
    }
    return cnt >= m;
}

int main() {
    scanf("%d %d", &n, &m);
    for (int i = 0; i < n; i++) scanf("%d", &x[i]);
    sort(x, x + n);
    int lo = 0, hi = 1000000000, ans = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (check(mid)) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    printf("%d\n", ans);
    return 0;
}
