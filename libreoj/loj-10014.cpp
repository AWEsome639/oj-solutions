// LOJ 10014 「一本通 1.2 练习 1」数列分段 II
// 二分答案：判定"每段和 <= x 最少需要几段 <= M"。
#include <cstdio>
#include <algorithm>
using namespace std;

static int N, M;
static int a[100005];

static bool ok(long long x) {
    int seg = 1;
    long long cur = 0;
    for (int i = 0; i < N; i++) {
        if ((long long)a[i] > x) return false;
        if (cur + a[i] > x) { seg++; cur = a[i]; if (seg > M) return false; }
        else cur += a[i];
    }
    return true;
}

int main() {
    if (scanf("%d %d", &N, &M) != 2) return 0;
    long long lo = 0, hi = 0;
    for (int i = 0; i < N; i++) {
        scanf("%d", &a[i]);
        hi += a[i];
        if (a[i] > lo) lo = a[i];
    }
    long long ans = hi;
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        if (ok(mid)) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    printf("%lld\n", ans);
    return 0;
}
