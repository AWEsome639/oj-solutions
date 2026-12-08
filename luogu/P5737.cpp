// P5737 【深基7.例3】闰年展示
// 输出 [x,y] 中闰年个数，再按递增顺序输出所有闰年年份
#include <cstdio>

bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int main() {
    int x, y;
    if (scanf("%d %d", &x, &y) != 2) return 0;

    int cnt = 0;
    for (int v = x; v <= y; ++v) {
        if (isLeap(v)) ++cnt;
    }
    printf("%d\n", cnt);

    if (cnt == 0) return 0;   // 区间内没有闰年：第二行不再输出空行
    bool first = true;
    for (int v = x; v <= y; ++v) {
        if (isLeap(v)) {
            if (!first) putchar(' ');
            printf("%d", v);
            first = false;
        }
    }
    putchar('\n');
    return 0;
}
