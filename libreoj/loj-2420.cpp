// loj-2420 「NOIP2015」神奇的幻方
// 题意：按题目给定的规则构造 N 阶奇数幻方（N 为奇数，N<=39）。
// 做法：直接按规则模拟（Siamese 方法）：
//   1 放在第一行中间；对 k=2..N^2：
//     若 (k-1) 在第一行最后一列      -> k 放在其正下方；
//     若 (k-1) 在第一行但不在最后一列 -> k 放在最后一行、右一列；
//     若 (k-1) 在最后一列但不在第一行 -> k 放在第一列、上一行；
//     否则若右上方为空               -> 放在右上方；
//     否则                           -> 放在正下方。
#include <cstdio>
using namespace std;

static int n;
static int a[42][42];

int main() {
    scanf("%d", &n);
    int r = 0, c = n / 2;
    a[r][c] = 1;
    for (int k = 2; k <= n * n; k++) {
        if (r == 0 && c == n - 1) {
            r = r + 1;
        } else if (r == 0) {
            r = n - 1;
            c = c + 1;
        } else if (c == n - 1) {
            c = 0;
            r = r - 1;
        } else if (a[r - 1][c + 1] == 0) {
            r = r - 1;
            c = c + 1;
        } else {
            r = r + 1;
        }
        a[r][c] = k;
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (j) printf(" ");
            printf("%d", a[i][j]);
        }
        printf("\n");
    }
    return 0;
}
