// LOJ 10012 「一本通 1.2 例 2」Best Cow Fences
// 答案 T = floor(1000 * max平均)。二分 T：存在长度 >= L 的段满足 sum(1000*A_i - T) >= 0。
// 全程整数，避免实数误差。
#include <cstdio>
#include <algorithm>
using namespace std;

static int n, L;
static int a[100005];
static long long B[100005];

static bool ok(long long T) {
    B[0] = 0;
    for (int i = 1; i <= n; i++) B[i] = B[i - 1] + (1000LL * a[i] - T);
    long long mn = 0;                              // min B[i], i <= j-L
    for (int j = L; j <= n; j++) {
        long long cand = B[j - L];
        if (cand < mn) mn = cand;
        if (B[j] - mn >= 0) return true;
    }
    return false;
}

int main() {
    if (scanf("%d %d", &n, &L) != 2) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    long long lo = 0, hi = 2000LL * 1000, ans = 0;
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        if (ok(mid)) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    printf("%lld\n", ans);
    return 0;
}
