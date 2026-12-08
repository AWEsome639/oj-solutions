// P1589 泥泞路：区间 [s,e) 用长度 L 的木板覆盖，求最少木板数
// 贪心：从左到右，每段从 max(s, 已覆盖右端) 开始一块块铺
#include <cstdio>
#include <algorithm>
using namespace std;
struct Seg { long long s, e; };
static Seg a[10005];
static bool cmpS(const Seg &x, const Seg &y) { return x.s < y.s; }
int main() {
    int n; long long L;
    if (scanf("%d %lld", &n, &L) != 2) return 0;
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &a[i].s, &a[i].e);
    sort(a, a + n, cmpS);
    long long pos = -1, ans = 0;      // pos = 已覆盖到的右端点（不含）
    for (int i = 0; i < n; ++i) {
        if (pos < a[i].s) pos = a[i].s;
        while (pos < a[i].e) { ++ans; pos += L; }
    }
    printf("%lld\n", ans);
    return 0;
}
