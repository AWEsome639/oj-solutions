// P1460 健康的荷斯坦奶牛：g ≤ 15 ⇒ 枚举全部 2^g 个子集
// ⚠️ 坑：按位掩码数值升序 ≠ 编号元组的字典序（{1,2,3} 掩码 14 < {0,1,4} 掩码 19，但元组字典序相反）
//        所以必须显式按 (种数, 元组字典序) 取最小
#include <cstdio>
static int req[30], feed[20][30], g_, v_;
static int bestSz, bestIdx[20], bestLen = -1;
static int cur[20];
static bool tupleLess(int *a, int la, int *b, int lb) {
    int m = la < lb ? la : lb;
    for (int i = 0; i < m; ++i) if (a[i] != b[i]) return a[i] < b[i];
    return la < lb;
}
int main() {
    if (scanf("%d", &v_) != 1) return 0;
    for (int i = 0; i < v_; ++i) scanf("%d", &req[i]);
    if (scanf("%d", &g_) != 1) return 0;
    for (int i = 0; i < g_; ++i)
        for (int j = 0; j < v_; ++j) scanf("%d", &feed[i][j]);
    int lim = 1 << g_;
    for (int mask = 1; mask < lim; ++mask) {
        int sum[30] = {0}, len = 0;
        for (int i = 0; i < g_; ++i)
            if (mask >> i & 1) {
                cur[len++] = i;
                for (int j = 0; j < v_; ++j) sum[j] += feed[i][j];
            }
        bool ok = true;
        for (int j = 0; j < v_; ++j) if (sum[j] < req[j]) { ok = false; break; }
        if (!ok) continue;
        if (bestLen < 0 || len < bestLen || (len == bestLen && tupleLess(cur, len, bestIdx, bestLen))) {
            bestLen = len; bestSz = len;
            for (int i = 0; i < len; ++i) bestIdx[i] = cur[i];
        }
    }
    if (bestLen < 0) return 0;
    printf("%d", bestLen);
    for (int i = 0; i < bestLen; ++i) printf(" %d", bestIdx[i] + 1);
    printf("\n");
    return 0;
}
