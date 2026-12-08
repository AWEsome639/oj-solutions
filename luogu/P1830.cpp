// P1830 轰炸III：n,m ≤ 100。对每个关键点统计被矩形覆盖的次数与最后一次是第几轮
#include <cstdio>
static int x1[100005], y1_[100005], x2[100005], y2_[100005];
int main() {
    int n, m, x, y;
    if (scanf("%d %d %d %d", &n, &m, &x, &y) != 4) return 0;
    for (int i = 1; i <= x; ++i) scanf("%d %d %d %d", &x1[i], &y1_[i], &x2[i], &y2_[i]);
    for (int q = 0; q < y; ++q) {
        int px, py;
        scanf("%d %d", &px, &py);
        int cnt = 0, last = 0;
        for (int i = 1; i <= x; ++i)
            if (px >= x1[i] && px <= x2[i] && py >= y1_[i] && py <= y2_[i]) { ++cnt; last = i; }
        if (cnt) printf("Y %d %d\n", cnt, last);
        else printf("N\n");
    }
    return 0;
}
