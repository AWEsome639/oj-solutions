// P1479 五子棋：5×5 棋盘放 n 颗子，问「五子连线数 k」所有可能取值的和
// 共 12 条线（5 行 + 5 列 + 2 主对角线），枚举全部 C(25,n) 种放法
#include <cstdio>
static int lineMask[12];
static int chosen[26], ccnt = 0;
static int possible[16];
static void initLines() {
    int idx = 0;
    for (int r = 0; r < 5; ++r) { int m = 0; for (int c = 0; c < 5; ++c) m |= 1 << (r * 5 + c); lineMask[idx++] = m; }
    for (int c = 0; c < 5; ++c) { int m = 0; for (int r = 0; r < 5; ++r) m |= 1 << (r * 5 + c); lineMask[idx++] = m; }
    int m1 = 0, m2 = 0;
    for (int i = 0; i < 5; ++i) { m1 |= 1 << (i * 5 + i); m2 |= 1 << (i * 5 + (4 - i)); }
    lineMask[idx++] = m1; lineMask[idx++] = m2;
}
static void rec(int start, int need) {
    if (need == 0) {
        int mask = 0;
        for (int i = 0; i < ccnt; ++i) mask |= 1 << chosen[i];
        int k = 0;
        for (int i = 0; i < 12; ++i) if ((mask & lineMask[i]) == lineMask[i]) ++k;
        possible[k] = 1;
        return;
    }
    for (int i = start; i <= 25 - need; ++i) { chosen[ccnt++] = i; rec(i + 1, need - 1); --ccnt; }
}
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n < 5) { printf("0\n"); return 0; }
    initLines();
    rec(0, n);
    int sum = 0;
    for (int k = 0; k <= 12; ++k) if (possible[k]) sum += k;
    printf("%d\n", sum);
    return 0;
}
