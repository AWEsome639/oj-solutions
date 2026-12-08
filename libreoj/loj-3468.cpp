// LOJ-3468 「JOI 2021 Final」有趣的家庭菜园 4
// 只能对区间整体 +1，设最终要加的量为 c_i >= 0，则一次区间 +1 相当于把一维差分
// 加到一个区间；用 c 的差分 d_i = c_i - c_{i-1} 表示时，最少操作数 = c_1 + sum_i max(0, d_i)。
// 枚举峰值 k：左侧要求 c_{i+1}-c_i >= A_i-A_{i+1}+1，右侧要求 c_i-c_{i+1} >= A_{i+1}-A_i+1。
// 左侧最多能"免费"抬到 P(k) = sum_{i<k} max(0, A_i-A_{i+1}+1)，右侧至少需要
// H(k) = sum_{i>=k} max(0, A_{i+1}-A_i+1)，差额必须额外花钱 ⇒ cost(k) = max(P(k), H(k))。
#include <cstdio>
#include <algorithm>
using namespace std;

static long long A[200005], pre[200005], suf[200005];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++) scanf("%lld", &A[i]);

    // pre[k] = sum_{i=0..k-1} max(0, A[i]-A[i+1]+1)  (峰值在 k，左侧上升所需)
    pre[0] = 0;
    for (int k = 1; k < n; k++) {
        long long g = A[k - 1] - A[k] + 1;
        pre[k] = pre[k - 1] + (g > 0 ? g : 0);
    }
    // suf[k] = sum_{i=k..n-2} max(0, A[i+1]-A[i]+1)  (峰值在 k，右侧下降所需)
    suf[n - 1] = 0;
    for (int k = n - 2; k >= 0; k--) {
        long long h = A[k + 1] - A[k] + 1;
        suf[k] = suf[k + 1] + (h > 0 ? h : 0);
    }

    long long ans = -1;
    for (int k = 0; k < n; k++) {
        long long cost = max(pre[k], suf[k]);
        if (ans < 0 || cost < ans) ans = cost;
    }
    printf("%lld\n", ans);
    return 0;
}
