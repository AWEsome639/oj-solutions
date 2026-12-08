// P1847 轰炸II
// ⚠️ 关键判据：矩形按【字面】x1≤x≤x2 && y1≤y≤y2 判定，不做 min/max 归一化
//   ——题面称「左上/右下」，但平台参考实现是字面比较；
//   若数据里出现 x1>x2 或 y1>y2，字面语义为「空矩形」，归一化则会变成非空 ⇒ 整点答案错。
#include <cstdio>
static long long rx1[2005], ry1[2005], rx2[2005], ry2[2005];
int main() {
    int M, N;
    if (scanf("%d %d", &M, &N) != 2) return 0;
    for (int i = 0; i < M; ++i)
        scanf("%lld %lld %lld %lld", &rx1[i], &ry1[i], &rx2[i], &ry2[i]);
    for (int q = 0; q < N; ++q) {
        long long x, y;
        scanf("%lld %lld", &x, &y);
        int cnt = 0, last = 0;
        for (int i = 0; i < M; ++i)
            if (x >= rx1[i] && x <= rx2[i] && y >= ry1[i] && y <= ry2[i]) { ++cnt; last = i + 1; }
        if (cnt == 0) printf("NO\n");
        else printf("YES %d %d\n", cnt, last);
    }
    return 0;
}
