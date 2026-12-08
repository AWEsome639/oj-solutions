// P1702 突击考试：A_i,B_i ∈ [1,5]。对每个 K 求「每排至少有一人能力为 K」的最长连续段
#include <cstdio>
static int A[100005], B[100005];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) scanf("%d %d", &A[i], &B[i]);
    int bestL = -1, bestK = 0;
    for (int K = 1; K <= 5; ++K) {
        int cur = 0, mx = 0;
        for (int i = 0; i < n; ++i) {
            if (A[i] == K || B[i] == K) { ++cur; if (cur > mx) mx = cur; }
            else cur = 0;
        }
        if (mx > bestL) { bestL = mx; bestK = K; }   // 严格大于才更新 ⇒ K 最小
    }
    printf("%d %d\n", bestL, bestK);
    return 0;
}
