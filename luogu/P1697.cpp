// P1697 Lifeguards B：N ≤ 100 个班次 [s,e)，必须解雇恰好 1 人，求剩余覆盖长度的最大值
// 做法：差分数组记每人贡献，枚举解雇谁，减掉再算覆盖
#include <cstdio>
#include <algorithm>
using namespace std;
static int s_[105], e_[105], cnt[1005];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        scanf("%d %d", &s_[i], &e_[i]);
        for (int t = s_[i]; t < e_[i]; ++t) ++cnt[t];
    }
    int best = 0;
    for (int i = 0; i < n; ++i) {
        for (int t = s_[i]; t < e_[i]; ++t) --cnt[t];
        int len = 0;
        for (int t = 0; t < 1000; ++t) if (cnt[t] > 0) ++len;
        best = max(best, len);
        for (int t = s_[i]; t < e_[i]; ++t) ++cnt[t];
    }
    printf("%d\n", best);
    return 0;
}
