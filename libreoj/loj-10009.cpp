// LOJ 10009 「一本通 1.1 练习 5」钓鱼
// 枚举最后停在哪个湖 k(1..k)，则路上耗时固定；剩余时间按 5 分钟为单位，
// 每次在 1..k 号湖里取当前边际收益最大的一个单位（各湖边际序列单调不增 => 贪心最优）。
#include <cstdio>
#include <algorithm>
using namespace std;

int main() {
    int n, H;
    if (scanf("%d %d", &n, &H) != 2) return 0;
    int F[105], D[105], T[105], cur[105];
    for (int i = 0; i < n; i++) scanf("%d", &F[i]);
    for (int i = 0; i < n; i++) scanf("%d", &D[i]);
    for (int i = 0; i < n - 1; i++) scanf("%d", &T[i]);
    int total = H * 12;              // 1 小时 = 12 个 5 分钟
    int best = 0, travel = 0;
    for (int k = 0; k < n; k++) {
        if (k > 0) travel += T[k - 1];
        int budget = total - travel;
        if (budget < 0) break;       // 再往右只会更远
        for (int i = 0; i <= k; i++) cur[i] = F[i];
        int sum = 0;
        for (int t = 0; t < budget; t++) {
            int bi = -1, bv = -1;
            for (int i = 0; i <= k; i++) if (cur[i] > bv) { bv = cur[i]; bi = i; }
            if (bv <= 0) break;      // 再钓也没有收益
            sum += bv;
            cur[bi] -= D[bi];
            if (cur[bi] < 0) cur[bi] = 0;
        }
        if (sum > best) best = sum;
    }
    printf("%d\n", best);
    return 0;
}
