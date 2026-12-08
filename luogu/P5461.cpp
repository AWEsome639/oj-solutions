// P5461 赦免战俘
// 2^n x 2^n 方阵递归分形：每块四等分后左上角整块赦免(0)，其余三块继续递归；
// 分到 1x1 仍未被赦免的位置记为 1（不被赦免）。全局数组初始 0 恰好就是"赦免"。
#include <cstdio>

const int MAXS = 1024;      // n<=10 -> 2^10 = 1024
int a[MAXS][MAXS];

// 处理以 (x,y) 为左上角、边长为 sz 的方阵（该方阵尚未被赦免）
void solve(int x, int y, int sz) {
    if (sz == 1) {          // 无法再分 => 不被赦免
        a[x][y] = 1;
        return;
    }
    int h = sz / 2;
    // 左上角 h x h 全部赦免，保持 0，无须改动
    solve(x, y + h, h);     // 右上
    solve(x + h, y, h);     // 左下
    solve(x + h, y + h, h); // 右下
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int sz = 1 << n;
    solve(0, 0, sz);

    for (int i = 0; i < sz; ++i) {
        for (int j = 0; j < sz; ++j) {
            if (j) putchar(' ');
            putchar('0' + a[i][j]);
        }
        putchar('\n');
    }
    return 0;
}
