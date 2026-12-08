// P5738 【深基7.例4】歌唱比赛
// 去掉一个最高分、一个最低分，取平均；求所有同学得分的最大值，保留两位小数
#include <cstdio>

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    double best = -1.0;
    for (int i = 0; i < n; ++i) {
        int sum = 0, mn = 11, mx = -1;
        for (int j = 0; j < m; ++j) {
            int v;
            if (scanf("%d", &v) != 1) return 0;
            sum += v;
            if (v < mn) mn = v;
            if (v > mx) mx = v;
        }
        double avg = (m > 2) ? (double)(sum - mn - mx) / (double)(m - 2) : 0.0;
        if (avg > best) best = avg;
    }
    printf("%.2f\n", best);
    return 0;
}
